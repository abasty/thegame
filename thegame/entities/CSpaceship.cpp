/*
 * CSpaceship.cpp
 *
 *  Created on: 27 mars 2011
 *      Author: alain
 */

#include "CSpaceship.h"
#include "CLuaContext.h"

CSpaceship::CSpaceship(const vector3df &position) : CEntity(), velocity(50), healthPoints(100)
{
	//	CLuaContext config("scripts/CSpaceship");

	_massInKg = 1e+3f;
	_reactorForceInN = _massInKg * 100.0f; // this will give a 100 m.s-2 acceleration each time applied
	_rotateSpeedInDegreesByFrame = 120.0f * Engine->dt_s;

	// The entity node defines only the position of the spaceship (empty node)

	// The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
	IMesh *mesh = Engine->Smgr->getMesh("media/sbird/sbird.obj");
	node = Engine->Smgr->addMeshSceneNode(mesh, 0, getNodeID());
	node->setPosition(position);
	node->setRotation(vector3df(0, 180, 0));
	node->setMaterialTexture(0, Engine->Driver->getTexture("media/images/tycho2-polar2.jpeg"));
	node->setMaterialTexture(1, Engine->Driver->getTexture("media/sbird/elian.jpg"));
	node->setMaterialType(video::EMT_REFLECTION_2_LAYER);

	// add a body to manage physics and a geometry to detect collision (but do not interact w/ physics)
	// FIXME: physics will not preserve the ship UP vector
	addBodyAndGeom(_massInKg, ECF_ACTIVE);
	/*	dBodySetLinearVel(bodyID, 0, 0, -velocity);
	dBodyAddRelTorque(bodyID, 0, 0, _reactorForceInN * 10);*/

	_reactorZ = dJointCreateLMotor(Engine->Level->odeWorldID, 0);
	dJointAttach(_reactorZ, bodyID, 0);
	dJointSetLMotorNumAxes(_reactorZ, 1);
	dJointSetLMotorAxis(_reactorZ, 0, 1, 0.0f, 0.0f, 1.0f);
	dJointSetLMotorParam(_reactorZ, dParamVel, -100);
	dJointSetLMotorParam(_reactorZ, dParamFMax, _reactorForceInN / 2.0);

	/*	_reactorXY = dJointCreateLMotor(Engine->Level->odeWorldID, 0);
	dJointAttach(_reactorXY, bodyID, 0);
	dJointSetLMotorNumAxes(_reactorXY, 2);
	dJointSetLMotorAxis(_reactorXY, 0, 0, 1.0f, 0.0f, 0.0f);
	dJointSetLMotorAxis(_reactorXY, 1, 0, 0.0f, 1.0f, 0.0f);
	dJointSetLMotorParam(_reactorXY, dParamVel, 0);
	dJointSetLMotorParam(_reactorXY, dParamFMax, _reactorForceInN / 2.0); */

	/*	_gyroscope = dJointCreateAMotor(Engine->Level->odeWorldID, 0);
	dJointAttach(_gyroscope, bodyID, 0);

	dJointSetAMotorNumAxes(_gyroscope, 1);
//	dJointSetAMotorNumAxes(_gyroscope, 3);
	dJointSetAMotorAxis(_gyroscope, 0, 1, 0.0f, 0.0f, 1.0f);
//	dJointSetAMotorAxis(_gyroscope, 1, 1, 0.0f, 1.0f, 0.0f);
//	dJointSetAMotorAxis(_gyroscope, 2, 1, 1.0f, 0.0f, 0.0f);
	dJointSetAMotorParam(_gyroscope, dParamVel, 0);
	dJointSetAMotorParam(_gyroscope, dParamFMax, _reactorForceInN); */

	node->setDebugDataVisible(EDS_BBOX);
}

CSpaceship::~CSpaceship()
{
	dJointDestroy(_reactorZ);
	//	dJointDestroy(_reactorXY);
	//	dJointDestroy(_gyroscope);
	node->remove();
}

void CSpaceship::beforeStep(u32 t)
{
	static u32 lastT = 0;

	// vector3df position = node->getAbsolutePosition();
	// roll computation

	// absolute vector for the target up vector
	// NOTE: this can be computed for example by a normalized vector on the line between a far "gravity" point and the center of the object
	// NOTE: For now, we just consider the plan (Ox,Oz) as the definition of the "horizontal plan".
	vector3df targetUpVector(0, 1, 0);

	// absolute vector of the current up vector
	matrix4 M;
	M.setRotationDegrees(node->getAbsoluteTransformation().getRotationDegrees());
	vector3df currentUpVector = vector3df(0, 1, 0);
	M.transformVect(currentUpVector);
	currentUpVector = currentUpVector.normalize();

	// roll angle between current and target up vector
	f64 rollDelta = vector2df(currentUpVector.X, currentUpVector.Y).getAngleWith(vector2df(targetUpVector.X, targetUpVector.Y));

	if (t - lastT > 1000)
	{
		char dbgStr[64];
		lastT = t;
		sprintf(dbgStr, "rollDelta = %f", rollDelta);
		// Engine->Device->getLogger()->log(dbgStr);

		const dReal *vODE = dBodyGetAngularVel(bodyID);
		vector3df v(vODE[0], vODE[1], vODE[2]);
		//		f32 norm = v.getLength();
		sprintf(dbgStr, "angular velo = %f %f %f", v.X, v.Y, v.Z);
		// Engine->Device->getLogger()->log(dbgStr);

		vODE = dBodyGetLinearVel(bodyID);
		v = vector3df(vODE[0], vODE[1], vODE[2]);
		f32 norm = v.getLength();
		sprintf(dbgStr, "linear velo = %f %f %f, l = %f", v.X, v.Y, v.Z, norm);
		// Engine->Device->getLogger()->log(dbgStr);

		dBodySetAngularVel(bodyID, 0, 0, 0);
	}

	/*	if (rollDelta > 1.0f)
	{
		if (_rotateSpeedInDegreesByFrame >= rollDelta)
			dBodyAddRelTorque(bodyID, 0, 0, _rotateSpeedInDegreesByFrame);
	} */
	//	dBodyAddForce(bodyID, 0, 0, _reactorForceInN);
}

void CSpaceship::step(u32 t)
{
}

void CSpaceship::collision(CEntity *e)
{
	// Engine->Device->getLogger()->log("### Collision");
}
