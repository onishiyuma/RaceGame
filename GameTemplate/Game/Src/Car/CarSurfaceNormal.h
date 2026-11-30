#pragma once
#include "ExEngine/bulletPhysics/src/btBulletCollisionCommon.h"

namespace CarSurfaceNormal
{
	// 接触法線は三角形の辺で横を向くことがあるため、床の分類には面そのものを使う。
	// 現在のステージで使用するbtBvhTriangleMeshShapeに対応する。
	inline bool GetMeshFaceNormal(
		const btCollisionWorld::LocalConvexResult& hit,
		const btVector3& vehiclePosition,
		btVector3& normal)
	{
		const auto* shape = hit.m_hitCollisionObject->getCollisionShape();
		if (!hit.m_localShapeInfo || shape->getShapeType() != TRIANGLE_MESH_SHAPE_PROXYTYPE)
			return false;
		const auto* mesh = static_cast<const btTriangleMeshShape*>(shape)->getMeshInterface();
		const int part = hit.m_localShapeInfo->m_shapePart;
		const int triangle = hit.m_localShapeInfo->m_triangleIndex;
		if (part < 0 || part >= mesh->getNumSubParts() || triangle < 0) return false;

		const unsigned char* vertices = nullptr;
		const unsigned char* indices = nullptr;
		int vertexCount, vertexStride, indexStride, triangleCount;
		PHY_ScalarType vertexType, indexType;
		mesh->getLockedReadOnlyVertexIndexBase(&vertices, vertexCount, vertexType,
			vertexStride, &indices, indexStride, triangleCount, indexType, part);
		struct Unlock
		{
			const btStridingMeshInterface* mesh;
			int part;
			~Unlock() { mesh->unLockReadOnlyVertexBase(part); }
		} unlock{ mesh, part };
		if (triangle >= triangleCount || !vertices || !indices) return false;

		btVector3 points[3];
		const auto* face = indices + triangle * indexStride;
		for (int i = 0; i < 3; ++i)
		{
			int index;
			switch (indexType)
			{
			case PHY_INTEGER: index = reinterpret_cast<const int*>(face)[i]; break;
			case PHY_SHORT: index = reinterpret_cast<const unsigned short*>(face)[i]; break;
			case PHY_UCHAR: index = face[i]; break;
			default: return false;
			}
			if (index < 0 || index >= vertexCount) return false;
			const auto* vertex = vertices + index * vertexStride;
			if (vertexType == PHY_FLOAT)
			{
				const auto* v = reinterpret_cast<const float*>(vertex);
				points[i].setValue(v[0], v[1], v[2]);
			}
			else if (vertexType == PHY_DOUBLE)
			{
				const auto* v = reinterpret_cast<const double*>(vertex);
				points[i].setValue(btScalar(v[0]), btScalar(v[1]), btScalar(v[2]));
			}
			else return false;
			points[i] = hit.m_hitCollisionObject->getWorldTransform()
				* (points[i] * mesh->getScaling());
		}

		btVector3 faceNormal = (points[1] - points[0]).cross(points[2] - points[0]);
		if (faceNormal.length2() <= SIMD_EPSILON * SIMD_EPSILON) return false;
		faceNormal.normalize();
		// 頂点の巻き順に依存せず車側を向ける。天井の下面は床扱いしない。
		if (faceNormal.dot(vehiclePosition - points[0]) < 0) faceNormal = -faceNormal;
		normal = faceNormal;
		return true;
	}
}
