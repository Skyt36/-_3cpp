#pragma once

#include <string>
#include "fstream"
#include "Matrix.h"
#include "AffineTransform.h"

class Model2D
{
private:
	int M, K;
	Matrix<> Vertices;
	Matrix<int> Edges;
	Matrix<> CumulativeAT;
	Matrix<> InitialVertices;
public:
	Model2D() : Vertices(), Edges() {}
	Model2D(const Matrix<> Vertices, const Matrix<int> Edges) :
		Vertices(Vertices), Edges(Edges), InitialVertices(Vertices), CumulativeAT(Identity()) {
	}
	Model2D(string, string);
	Matrix<> GetVertices() { return Vertices; }
	Matrix<int> GetEdges() { return Edges; }
	double GetVertexX(int);
	double GetVertexY(int);
	void Apply(Matrix<>);
	int GetM() { return M; }
	int GetK() { return K; }
};

Model2D::Model2D(string VerticesFile, string EdgesFile)
{
	M = 0;
	double temp;
	ifstream VerticesMap(VerticesFile);
	while (!VerticesMap.eof()) {
		VerticesMap >> temp;
		M++;
	}
	M /= 3;
	Vertices = Matrix<>(3, M);
	VerticesMap.close();
	VerticesMap.open(VerticesFile);
	VerticesMap >> Vertices;
	VerticesMap.close();
	K = 0;
	ifstream EdgesMap(EdgesFile);
	while (!EdgesMap.eof()) {
		EdgesMap >> temp;
		K++;
	}
	K /= 2;
	Edges = Matrix<int>(K, 2);
	EdgesMap.close();
	EdgesMap.open(EdgesFile);
	EdgesMap >> Edges;
	EdgesMap.close();
	InitialVertices = Vertices;
	CumulativeAT = Identity();
}

double Model2D::GetVertexX(int i)
{
	return Vertices(1, i) / Vertices(3, i);
}

double Model2D::GetVertexY(int i)
{
	return Vertices(2, i) / Vertices(3, i);
}
void Model2D::Apply(Matrix<> AT)
{
	CumulativeAT = AT * CumulativeAT;
	Vertices = CumulativeAT * InitialVertices;
}
