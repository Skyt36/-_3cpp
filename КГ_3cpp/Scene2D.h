#pragma once

#include "Camera2D.h"
#include "Model2D.h"

class Scene2D : public Camera2D
{
private:
	typedef double (*Func)(double);
public:
	Model2D model;
	Scene2D(double L, double R, double B, double T, Model2D model) : Camera2D(L, R, B, T)
	{
		this->model = model;
	}
	void Render(HDC dc)
	{
		for (int i = 1; i <= model.GetK(); i++) {
			int
				begin = model.GetEdges()(i, 1),
				end = model.GetEdges()(i, 2);
			MoveTo(model.GetVertexX(begin), model.GetVertexY(begin));
			LineTo(dc, model.GetVertexX(end), model.GetVertexY(end));
		}
	}
};
