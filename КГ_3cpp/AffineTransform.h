#pragma once

#include "Matrix.h"

Matrix<> Translation(double x, double y)
{
	double T[9] = {
		1, 0, x,
		0, 1, y,
		0, 0, 1 };
	return Matrix<>(3, T);
}

Matrix<> Identity()
{
	double I[9] = {
		1,0,0,
		0,1,0,
		0,0,1
	};
	return Matrix<>(3, I);
}

Matrix<> Rotation(double t)
{
	double R[9] = {
		cos(t),-sin(t),0,
		sin(t),cos(t),0,
		0,0,1
	};
	return Matrix<>(3, R);
}

Matrix<> Rotation(double c, double s)
{
	double sq = 1 / sqrt(c * c + s * s);
	c *= sq;
	s *= sq;
	double R[9] = {
		c,-s,0,
		s,c,0,
		0,0,1
	};
	return Matrix<>(3, R);
}

Matrix<> Scaling(double kx, double ky)
{
	double S[9] = {
		kx,0,0,
		0,ky,0,
		0,0,1
	};
	return Matrix<>(3, S);
}

// Identity() - тождественное АП;
// Rotation(t) - поворот на угол t;
// Rotation(c, s) - поворот на угол, косинус и синус которого пропорциональны величинам c и s;
// Scaling(kx, ky) - масштабирование;
// Mapping (различные виды отражений) - по желанию, для создания матриц отражения можно использовать функцию Scaling.
