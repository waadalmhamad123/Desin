#ifndef Camera2_YH
#define Camera2_YH

#include <gl.h>
#include <glu.h>
#include <glut.h>
#include <glaux.h>
#include <cmath>
#include <windows.h>
#include <iostream>

using namespace std;

#define PI 3.141592653589
#define PIdiv180 (PI/180.0)

/////////////////////////////////
//Note: All angles in degrees  //
/////////////////////////////////

struct Vector3dStruct
{
	GLfloat x, y, z;
};
Vector3dStruct Vector3dCreate(GLfloat x, GLfloat y, GLfloat z);
Vector3dStruct NormalizeVector3d(Vector3dStruct v);

class Camera
{
public:
	Vector3dStruct View;
	Vector3dStruct RightVector;
	Vector3dStruct Up;
	Vector3dStruct Position, Position3;
	Vector3dStruct PositionNew;

	GLfloat RotatedX, RotatedY, RotatedZ;

	bool is3rdPerson;
	bool doorClosed;

public:
	Camera();				//inits the values (Position: (0|0|0) Target: (0|0|-1) )
	void Render();			//executes some glRotates and a glTranslate command
	//Note: You should call glLoadIdentity before using Render

	void Move(Vector3dStruct Direction);
	void RotateX(GLfloat Angle);
	void RotateY(GLfloat Angle);
	void RotateZ(GLfloat Angle);

	void MoveForward(GLfloat Distance);
	void MoveUpward(GLfloat Distance);
	void MoveRight(GLfloat Distance);

	void SetRotateX(GLfloat Angle);

	void camKBfunc(bool keys[]);
	bool colide(Vector3dStruct Position);
	//void setPos(Vector3dStruct Position);
};

#endif