#include <windows.h>		// Header File For Windows
#include <gl/GL.h>				// Header File For The OpenGL32 Library
#include <gl/glu.h>			// Header File For The GLu32 Library
//#include <gl/glut.h>			// Header File For The GLut32 Library
#include <fstream>
#include <math.h>

#include "Camera2.h"

#include <stdlib.h>   /* for exit */

#define SQR(x) (x*x)

#define NULL_VECTOR Vector3dCreate(0.0f,0.0f,0.0f)

Vector3dStruct Vector3dCreate(GLfloat x, GLfloat y, GLfloat z)
{
	Vector3dStruct tmp;
	tmp.x = x;
	tmp.y = y;
	tmp.z = z;
	return tmp;
}

GLfloat LengthVector3d(Vector3dStruct * v)
{
	return (GLfloat)(sqrt(SQR(v->x) + SQR(v->y) + SQR(v->z)));
}

Vector3dStruct NormalizeVector3d(Vector3dStruct v)
{
	Vector3dStruct res;
	float L = LengthVector3d(&v);
	if (L == 0.0f) return NULL_VECTOR;
	res.x = v.x / L;
	res.y = v.y / L;
	res.z = v.z / L;
	return res;
}

Vector3dStruct operator+ (Vector3dStruct v, Vector3dStruct u)
{
	Vector3dStruct res;
	res.x = v.x + u.x;
	res.y = v.y + u.y;
	res.z = v.z + u.z;
	return res;
}
Vector3dStruct operator- (Vector3dStruct v, Vector3dStruct u)
{
	Vector3dStruct res;
	res.x = v.x - u.x;
	res.y = v.y - u.y;
	res.z = v.z - u.z;
	return res;
}


Vector3dStruct operator* (Vector3dStruct v, float r)
{
	Vector3dStruct res;
	res.x = v.x*r;
	res.y = v.y*r;
	res.z = v.z*r;
	return res;
}

Vector3dStruct CrossProduct(Vector3dStruct * u, Vector3dStruct * v)
{
	Vector3dStruct resVector;
	resVector.x = u->y*v->z - u->z*v->y;
	resVector.y = u->z*v->x - u->x*v->z;
	resVector.z = u->x*v->y - u->y*v->x;

	return resVector;
}
float operator* (Vector3dStruct v, Vector3dStruct u)	//dot product
{
	return v.x*u.x + v.y*u.y + v.z*u.z;
}




/***************************************************************************************/

Camera::Camera()
{
	Position = Vector3dCreate(0.0, 0.0, 0.0);
	View = Vector3dCreate(0.0, 0.0, -1.0);
	RightVector = Vector3dCreate(1.0, 0.0, 0.0);
	Up = Vector3dCreate(0.0, 1.0, 0.0);

	RotatedX = RotatedY = RotatedZ = 0.0;

	is3rdPerson = false;
}

void Camera::Move(Vector3dStruct Direction)
{
	Position = Position + Direction;
}

void Camera::RotateX(GLfloat Angle)
{

	RotatedX += Angle;
	//Rotate viewdir around the right vector:
	View = NormalizeVector3d(View*cosf(Angle*PIdiv180) + Up*sinf(Angle*PIdiv180));
	//now compute the new UpVector (by cross product)
	Up = CrossProduct(&View, &RightVector)*-1;
}

void Camera::RotateY(GLfloat Angle)
{
	RotatedY += Angle;
	//Rotate viewdir around the up vector:
	View = NormalizeVector3d(View*cosf(Angle*PIdiv180) - RightVector*sinf(Angle*PIdiv180));
	//now compute the new RightVector (by cross product)
	RightVector = CrossProduct(&View, &Up);
}

void Camera::RotateZ(GLfloat Angle)
{
	RotatedZ += Angle;
	//Rotate viewdir around the right vector:
	RightVector = NormalizeVector3d(RightVector*cosf(Angle*PIdiv180) + Up*sinf(Angle*PIdiv180));
	//now compute the new UpVector (by cross product)
	Up = CrossProduct(&View, &RightVector)*-1;
}

void Camera::Render(void)
{	
	Vector3dStruct ViewPoint, ViewPoint3, View3;
	
	if (is3rdPerson == true){
		ViewPoint3 = Position;
		Position3 = Position - View;

		gluLookAt(Position3.x, Position3.y, Position3.z,
			ViewPoint3.x, ViewPoint3.y, ViewPoint3.z,
			Up.x, Up.y, Up.z);
	}
	else{
		ViewPoint = Position + View;

		gluLookAt(Position.x, Position.y, Position.z,
			ViewPoint.x, ViewPoint.y, ViewPoint.z,
			Up.x, Up.y, Up.z);
	}

}

void Camera::MoveForward(GLfloat Distance)
{
	PositionNew = Position + (View*Distance);
	if (colide(PositionNew) == false)
		Position = PositionNew;
}

void Camera::MoveRight(GLfloat Distance)
{
	PositionNew = Position + (RightVector*Distance);
	if (colide(PositionNew) == false)
		Position = PositionNew;
}

void Camera::MoveUpward(GLfloat Distance)
{
	PositionNew = Position + (Up*Distance);
	if (colide(PositionNew) == false)
		Position = PositionNew;
}


void Camera::SetRotateX(GLfloat Angle)
{
	View = Vector3dCreate(0.0, 0.0, -1.0);
	RightVector = Vector3dCreate(1.0, 0.0, 0.0);
	Up = Vector3dCreate(0.0, 1.0, 0.0);
	RotatedX = Angle;
}


void Camera::camKBfunc(bool keys[])
{
	GLfloat dis = 0.03;
	GLfloat ang = 1;

	if (keys['I'])
		RotateX(ang);
	if (keys['K'])
		RotateX(-ang);
	if (keys['L'])
		RotateY(-ang);
	if (keys['J'])
		RotateY(ang);
	if (keys['U'])
		RotateZ(ang);
	if (keys['O'])
		RotateZ(-ang);

	if (keys['W'])
		MoveForward(dis);
	if (keys['S'])
		MoveForward(-dis);
	if (keys['D'])
		MoveRight(dis);
	if (keys['A'])
		MoveRight(-dis);
	if (keys['E'])
		MoveUpward(dis);
	if (keys['Q'])
		MoveUpward(-dis);
}


bool Camera::colide(Vector3dStruct Position){
	return false;

	if (Position.y <= 0.1)
		return true;

	if (Position.y >= 5)
		return true;

	if (/*doorClosed == true &&*/
		Position.x >= -1 && Position.x <= 1 && 
		Position.z >= -1 && Position.z <= 1)
		return true;

	return false;
}