
#include "stdafx.h"
#include "CarCollider.h"
#include "physics/Physics.h"
#include "CarPhysicsState.h"
#include "CarSurfaceNormal.h"

namespace
{
	// 法線のY成分がこの値以上なら走行可能な床面として扱う。
	//TODO:この法線の角度で壁か床化を判定するのは、仮の実装だから、将来的にもっと良い方法に置き換える。
	constexpr float MIN_GROUND_NORMAL_Y = 0.7f;

	/// <summary>
	/// btトランスフォームを作る。
	/// </summary>
	/// <param name="position"></param>
	/// <param name="rotation"></param>
	/// <returns></returns>
	btTransform MakeTransform(const Vector3& position, const Quaternion& rotation)
	{
		btTransform transform;
		transform.setIdentity();
		transform.setOrigin(btVector3(position.x, position.y, position.z));
		transform.setRotation(btQuaternion(rotation.x, rotation.y, rotation.z, rotation.w));
		return transform;
	}

	/// <summary>
	/// スイープ判定で、トリガーや走行可能な床面を除外して、
	/// 最も近い障害物との衝突を取得するためのコールバック。
	/// </summary>
	struct SolidSweepCallback : btCollisionWorld::ClosestConvexResultCallback
	{
		SolidSweepCallback(const btVector3& from, const btVector3& to)
			: btCollisionWorld::ClosestConvexResultCallback(from, to), m_startPosition(from)
		{}

		btVector3 m_startPosition;

		/// <summary>
		/// 衝突候補を判定対象に含めるか決める。
		/// </summary>
		/// <param name="proxy"></param>
		/// <returns></returns>
		bool needsCollision(btBroadphaseProxy* proxy) const override
		{
			if (!btCollisionWorld::ClosestConvexResultCallback::needsCollision(proxy))return false;

			// 衝突候補のオブジェクトを取得する。
			const auto* object = static_cast<const btCollisionObject*>(proxy->m_clientObject);

			//接触応答がないトリガーは判定対象に入れない。
			return object != nullptr && object->hasContactResponse();
		}


		/// <summary>
		/// Convex Sweep Testの衝突結果を受け取って、
		/// 走行可能な床面を除外して最も近い障害物との衝突を記録する。
		/// </summary>
		/// <param name="hit">検出された衝突結果。</param>
		/// <param name="normalInWorldSpace">
		/// 衝突法線がワールド座標系で表されているか。
		/// </param>
		/// <returns>衝突探索に使用する衝突割合。</returns>
		btScalar addSingleResult(
			btCollisionWorld::LocalConvexResult& hit,
			bool normalInWorldSpace
		) override
		{
			//衝突した面の法線を取得する。
			btVector3 normal = hit.m_hitNormalLocal;

			// 法線をワールド座標系に変換する。
			if (!normalInWorldSpace)
			{
				normal =
					hit.m_hitCollisionObject
					->getWorldTransform()
					.getBasis() * normal;
			}

			normal.normalize();

			// メッシュでは辺の接触法線ではなく、三角形の面法線で床を分類する。
			// 壁との衝突応答には元の接触法線を保持する。
			CarSurfaceNormal::GetMeshFaceNormal(hit, m_startPosition, normal);
			// 走行可能な床面は、障害物として扱わない。
			if (normal.y() >= MIN_GROUND_NORMAL_Y)
			{
				//衝突しても、衝突割合を1にすることで衝突探索を続ける。
				//親クラスのaddSingleResultを呼ばないから、衝突は記録されない。
				return btScalar(1.0f);
			}

			//床と判定されなかったら、障害物として扱う。
			//親クラスのaddSingleResultが呼ばれて初めて、衝突を記録するのでaddSingleResultを読んでいる。
			return btCollisionWorld::ClosestConvexResultCallback::addSingleResult(hit, normalInWorldSpace);
		}

	};


	/// <summary>
	/// Triggerと走行できない面を除外する地面判定用コールバック。
	/// </summary>
	struct GroundRayCallback
		: btCollisionWorld::ClosestRayResultCallback
	{
		GroundRayCallback(
			const btVector3& from,
			const btVector3& to
		)
			: btCollisionWorld::ClosestRayResultCallback(from, to)
		{}

		bool needsCollision(btBroadphaseProxy* proxy) const override
		{
			if (!btCollisionWorld::ClosestRayResultCallback::
				needsCollision(proxy))
			{
				return false;
			}

			const auto* object =
				static_cast<const btCollisionObject*>(
					proxy->m_clientObject
					);

			return object != nullptr &&
				object->hasContactResponse();
		}

		btScalar addSingleResult(
			btCollisionWorld::LocalRayResult& hit,
			bool normalInWorldSpace
		) override
		{
			// 衝突した面の法線を取得する。
			btVector3 normal = hit.m_hitNormalLocal;

			// 法線をワールド座標系に変換する。
			if (!normalInWorldSpace)
			{
				normal =
					hit.m_collisionObject->getWorldTransform()
					.getBasis() * normal;
			}

			normal.normalize();

			// 走行できない傾斜や壁は無視する。
			if (normal.y() < MIN_GROUND_NORMAL_Y)
			{
				// 衝突しても、衝突割合を1にすることで衝突探索を続ける。
				return btScalar(1.0f);
			}

			// 衝突した面が走行可能な床面なら、衝突を記録する。
			return btCollisionWorld::ClosestRayResultCallback::
				addSingleResult(hit, normalInWorldSpace);
		}
	};
}

bool CarCollider::Init(const Vector3& size)
{
	// BoxCollider::Createは全長を受け取り、内部で半分のサイズに変換する。
	if (!std::isfinite(size.x) || !std::isfinite(size.y) || !std::isfinite(size.z) ||
		size.x <= 0.0f || size.y <= 0.0f || size.z <= 0.0f)
	{
		K2_ASSERT(false, "CarColliderのサイズが不正です。");
		return false;
	}

	m_collider.Create(size);

	// 車体中心から底面までの距離。
	m_halfHeight = size.y * 0.5f;

	m_isInitialized = true;
	return true;
}

#ifdef K2_DEBUG
float CarCollider::GetInitialObstaclePenetrationDepth(
	const Vector3& position, const Quaternion& rotation) const
{
	auto* physicsWorld = nsK2EngineLow::PhysicsWorld::GetInstance();
	K2_ASSERT(m_isInitialized && physicsWorld != nullptr,
		"初期配置の検証にはCarColliderとPhysicsWorldの初期化が必要です。");
	if (!m_isInitialized || physicsWorld == nullptr) return 0.0f;

	// ワールドには登録せず、初期姿勢のボックスと既存の地形との接触を調べる。
	btCollisionObject probe;
	probe.setCollisionShape(m_collider.GetBody());
	probe.setWorldTransform(MakeTransform(position, rotation));

	struct InitialContactCallback : btCollisionWorld::ContactResultCallback
	{
		const btCollisionObject* probe;
		float maxDepth = 0.0f;

		explicit InitialContactCallback(const btCollisionObject* object) : probe(object) {}

		bool needsCollision(btBroadphaseProxy* proxy) const override
		{
			if (!btCollisionWorld::ContactResultCallback::needsCollision(proxy)) return false;
			const auto* object = static_cast<const btCollisionObject*>(proxy->m_clientObject);
			return object != nullptr && object->hasContactResponse();
		}

		btScalar addSingleResult(btManifoldPoint& contact,
			const btCollisionObjectWrapper* object0, int, int,
			const btCollisionObjectWrapper*, int, int) override
		{
			// Bulletの法線はBからA向き。車体を押し出す方向にそろえる。
			const btVector3 normal = object0->getCollisionObject() == probe
				? contact.m_normalWorldOnB : -contact.m_normalWorldOnB;
			if (normal.y() >= MIN_GROUND_NORMAL_Y) return btScalar(0.0f);

			const float depth = -static_cast<float>(contact.getDistance());
			if (depth > maxDepth) maxDepth = depth;
			return btScalar(0.0f);
		}
	} callback(&probe);

	physicsWorld->GetDynamicWorld()->contactTest(&probe, callback);
	return callback.maxDepth;
}
#endif

CarCollisionResult CarCollider::CheckObstacleCollision(
	const Vector3& startPosition,
	const Quaternion& startRotation,
	const Vector3& endPosition,
	const Quaternion& endRotation
) const
{
	CarCollisionResult result;
	if (!m_isInitialized)
	{
		K2_ASSERT(false, "CarColliderが初期化されていません。");
		return result;
	}

	const auto* physicsWorld = nsK2EngineLow::PhysicsWorld::GetInstance();
	if (physicsWorld == nullptr)
	{
		K2_ASSERT(false, "PhysicsWorldが初期化されていません。");
		return result;
	}

	const btTransform from = MakeTransform(startPosition, startRotation);
	const btTransform to = MakeTransform(endPosition, endRotation);

	// このBullet版はスイープ方向を正規化するため、停止中はアサートになる。
	// Bulletと同じ判定で、正規化できない移動量のスイープを省略する。
	// 現在の車は停止中に旋回しない。地面判定は呼び出し元で別途行う。
	if ((to.getOrigin() - from.getOrigin()).fuzzyZero())
	{
		return result;
	}

	SolidSweepCallback callback(from.getOrigin(), to.getOrigin());

	// 剛体の力学計算は使わず、ボックス形状の移動経路だけを問い合わせる。
	physicsWorld->ConvexSweepTest(
		static_cast<const btConvexShape*>(m_collider.GetBody()),
		from,
		to,
		callback
	);

	//衝突してるなら、CarCollisionResultを作る。
	if (callback.hasHit())
	{
		result.isHit = true;
		result.hitFraction = static_cast<float>(callback.m_closestHitFraction);
		result.hitPosition = Vector3(
			callback.m_hitPointWorld.x(),
			callback.m_hitPointWorld.y(),
			callback.m_hitPointWorld.z()
		);
		result.hitNormal = Vector3(
			callback.m_hitNormalWorld.x(),
			callback.m_hitNormalWorld.y(),
			callback.m_hitNormalWorld.z()
		);
	}

	return result;
}

GroundContact CarCollider::CheckGround(
	const Vector3& position,
	float probeDistance
) const
{
	GroundContact result;

	if (!m_isInitialized)
	{
		K2_ASSERT(false, "CarColliderが初期化されていません。");
		return result;
	}

	if (!std::isfinite(probeDistance) || probeDistance < 0.0f)
	{
		K2_ASSERT(false, "地面判定距離が不正です。");
		return result;
	}

	auto* physicsWorld = nsK2EngineLow::PhysicsWorld::GetInstance();

	if (physicsWorld == nullptr)
	{
		K2_ASSERT(false, "PhysicsWorldが初期化されていません。");
		return result;
	}

	// 車体中心から底面を越えてレイを飛ばす。
	const float rayLength = m_halfHeight + probeDistance;

	const btVector3 from(
		position.x,
		position.y,
		position.z
	);

	const btVector3 to(
		position.x,
		position.y - rayLength,
		position.z
	);

	GroundRayCallback callback(from, to);

	// 地面の法線も必要なので、Bulletのレイ判定を直接利用する。
	physicsWorld->GetDynamicWorld()->rayTest(
		from,
		to,
		callback
	);

	if (!callback.hasHit())
	{
		return result;
	}

	result.isHit = true;

	result.hitPosition = Vector3(
		callback.m_hitPointWorld.x(),
		callback.m_hitPointWorld.y(),
		callback.m_hitPointWorld.z()
	);

	result.hitNormal = Vector3(
		callback.m_hitNormalWorld.x(),
		callback.m_hitNormalWorld.y(),
		callback.m_hitNormalWorld.z()
	);

	// 車体の底面から地面までの垂直距離。
	result.distance =
		static_cast<float>(callback.m_closestHitFraction) * rayLength
		- m_halfHeight;

	return result;
}
