#include <btBulletCollisionCommon.h>
#include <cstdio>
#include <cmath>
#include <initializer_list>
#include "../Game/Src/Car/CarSurfaceNormal.h"
struct Sweep : btCollisionWorld::ClosestConvexResultCallback {
 btVector3 start; Sweep(const btVector3& a,const btVector3& b):ClosestConvexResultCallback(a,b),start(a){}
 btScalar addSingleResult(btCollisionWorld::LocalConvexResult& h,bool world) override {
  btVector3 n=h.m_hitNormalLocal;
  if(!world)n=h.m_hitCollisionObject->getWorldTransform().getBasis()*n;
  n.normalize();
  CarSurfaceNormal::GetMeshFaceNormal(h,start,n);
  if(n.y()>=.7f)return 1;
  return ClosestConvexResultCallback::addSingleResult(h,world);
 }
};
int failures=0;
int main(){
 for(int grid : {200,10}) for(float slope : {0.f,.01f,.05f}) for(float drop : {0.f,-.136111f}) {
 btDefaultCollisionConfiguration config; btCollisionDispatcher dispatcher(&config); btDbvtBroadphase broad;
 btCollisionWorld world(&dispatcher,&broad,&config);
 btTriangleMesh mesh;
 auto y=[&](float x,float z){return slope*btMax(0.f,z+x*.3f);};
 for(int x=-100;x<100;x+=grid)for(int z=-100;z<100;z+=grid){
 btVector3 a(x,y(x,z),z),b(x+grid,y(x+grid,z),z),c(x,y(x,z+grid),z+grid),d(x+grid,y(x+grid,z+grid),z+grid);
 mesh.addTriangle(a,c,b);mesh.addTriangle(b,c,d);
 }
 btBvhTriangleMeshShape shape(&mesh,true);btCollisionObject obj;obj.setCollisionShape(&shape);world.addCollisionObject(&obj);
 btBoxShape car(btVector3(10,5,15));int hits=0;float maxLateral=0;btVector3 sample(0,0,0);
 for(float z=-70;z<70;z+=.5f){
 btTransform from,to;from.setIdentity();to.setIdentity();from.setOrigin(btVector3(0,5+y(0,z),z));to.setOrigin(from.getOrigin()+btVector3(0,drop,5));
 Sweep cb(from.getOrigin(),to.getOrigin());world.convexSweepTest(&car,from,to,cb);
 if(cb.hasHit()){
 ++hits;btVector3 v(0,drop<0?-980.f/60.f:0.f,300.f);auto n=cb.m_hitNormalWorld.normalized();
 float dot=v.dot(n); if(dot<0)v-=n*dot;
 if(btFabs(v.x())>maxLateral){maxLateral=btFabs(v.x());sample=n;}
 }
 }
 printf("grid=%d slope=%.3f gravity=%d wall_hits=%d/280 max_lateral_speed=%.5f normal=(%.5f,%.5f,%.5f)\n",grid,slope,drop<0,hits,maxLateral,sample.x(),sample.y(),sample.z());if(hits)++failures;world.removeCollisionObject(&obj);
 }
 // Verify real obstacles still stop a sweep, including underside and transformed meshes.
 for(int kind=0;kind<5;++kind){
 btDefaultCollisionConfiguration config;btCollisionDispatcher dispatcher(&config);btDbvtBroadphase broad;btCollisionWorld world(&dispatcher,&broad,&config);
 btTriangleMesh mesh;btVector3 a(-100,0,-100),b(-100,0,100),c(100,0,-100),d(100,0,100);
 mesh.addTriangle(a,b,c);mesh.addTriangle(c,b,d);
 btBvhTriangleMeshShape shape(&mesh,true);btBoxShape wall(btVector3(100,100,1));btCollisionObject obj;
 obj.setCollisionShape(kind==4?static_cast<btCollisionShape*>(&wall):&shape);
 btTransform transform;transform.setIdentity();
 if(kind==0)transform.setRotation(btQuaternion(btVector3(1,0,0),SIMD_HALF_PI)); // vertical wall
 if(kind==1)transform.setRotation(btQuaternion(btVector3(1,0,0),-SIMD_PI/3)); // 60-degree slope
 if(kind==2)transform.setOrigin(btVector3(0,10,0)); // ceiling
 if(kind==3){transform.setRotation(btQuaternion(btVector3(0,0,1),SIMD_PI));transform.setOrigin(btVector3(0,-5,0));shape.setLocalScaling(btVector3(2,1,3));} // reversed winding floor
 obj.setWorldTransform(transform);world.addCollisionObject(&obj);
 btBoxShape car(btVector3(10,5,15));btTransform from,to;from.setIdentity();to.setIdentity();
 from.setOrigin(btVector3(0,5,-30));to.setOrigin(btVector3(0,5,30));
 if(kind==2){from.setOrigin(btVector3(0,0,0));to.setOrigin(btVector3(0,20,0));}
 if(kind==3){from.setOrigin(btVector3(0,0,-30));to.setOrigin(btVector3(0,-.136111f,30));}
 Sweep cb(from.getOrigin(),to.getOrigin());world.convexSweepTest(&car,from,to,cb);
 bool expected=kind!=3;if(cb.hasHit()!=expected)++failures;
 printf("obstacle_case=%d hit=%d expected=%d\n",kind,cb.hasHit(),expected);world.removeCollisionObject(&obj);
 }
 printf("failures=%d\n",failures);return failures?1:0;
}
