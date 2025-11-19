#pragma once

#include <windows.h>

class Camera2D
{
protected:
	double L, R, B, T;					// Мировые координаты границ рабочей области окна
	int W, H;							// Разрешение рабочей области окна
	int WorldToScreenX(double X)		// Переход от мировых координат к экранным (для абсциссы)
	{
		return int((X - L) / (R - L) * W);
	}
	int WorldToScreenY(double Y)		// Переход от мировых координат к экранным (для ординаты)
	{
		return int((T - Y) / (T - B) * H);
	}
	double ScreenToWorldX(int X)		// Переход от экранных координат к мировым (для абсциссы)
	{
		return L + (R - L) * (X + 0.5) / double(W);
	}
	double ScreenToWorldY(int Y)		// Переход от экранных координат к мировым (для ординаты)
	{
		return T - (T - B) * (Y + 0.5) / double(H);
	}
private:
	double posX, posY, previousX, previousY;					// Позиция графического курсора в мировых координатах (для функций MoveTo и LineTo)
	bool isDragging;
public:
	Camera2D(double L, double R, double B, double T) : L(L), R(R), B(B), T(T)
	{
	}
	void Clear(HDC dc)
	{
		// Очистка рабочей области окна
		RECT r;
		GetClientRect(WindowFromDC(dc), &r);
		Rectangle(dc, -1, -1, r.right + 2, r.bottom + 2);
	}
	void SetResolution(HDC dc)
	{
		// Данная процедура вызывается при изменении размеров окна
		// В ней задаются значения величин W, H, а также настраиваются значения параметров L, R, B, T таким образом, чтобы обеспечить одинаковые масштабы по координатным осям
		RECT r;
		GetClientRect(WindowFromDC(dc), &r);
		W = r.right + 1;
		H = r.bottom + 1;
		double
			slg1 = (B + T) / 2,
			slg2 = (R - L) * H / (2 * double(W));
		B = slg1 - slg2;
		T = slg1 + slg2;
	}
	void MoveTo(double X, double Y)
	{
		// Перемещение графического курсора (posX, posY)
		// Обратите внимание, что мы действуем в мировых координатах
		posX = X;
		posY = Y;
	}
	void LineTo(HDC dc, double X, double Y)
	{
		// Отрисовка линии из текущей позиции графического курсора в точку (X, Y) и его перемещение в эту точку
		// Обратите внимание, что мы действуем в мировых координатах
		// При отрисовке линии могут быть использованы WinApi функции
		// ::MoveToEx(dc, Xs, Ys, nullptr) и ::LineTo(dc, Xs, Ys)
		::MoveToEx(dc, WorldToScreenX(posX), WorldToScreenY(posY), nullptr);
		::LineTo(dc, WorldToScreenX(X), WorldToScreenY(Y));
		MoveTo(X, Y);
	}
	void Axes(HDC dc)
	{
		// Отрисовка координатных осей
		MoveTo(L, 0);
		LineTo(dc, R, 0);
		MoveTo(0, T);
		LineTo(dc, 0, B);
	}
	void StartDragging(int X, int Y)
	{
		isDragging = true;
		previousX = ScreenToWorldX(X);
		previousY = ScreenToWorldY(Y);
	}
	void Drag(int X, int Y)
	{
		double
			L1 = L + previousX - ScreenToWorldX(X),
			R1 = R + previousX - ScreenToWorldX(X),
			T1 = T + previousY - ScreenToWorldY(Y),
			B1 = B + previousY - ScreenToWorldY(Y);
		L = L1;
		R = R1;
		T = T1;
		B = B1;
	}
	void StopDragging()
	{
		isDragging = false;
	}
	bool IsDragging()
	{
		return isDragging;
	}
	void ReSize(int X, int Y, double k)
	{
		double
			L1 = (ScreenToWorldX(X) * (k - 1) + L) / k,
			R1 = (ScreenToWorldX(X) * (k - 1) + R) / k,
			T1 = (ScreenToWorldY(Y) * (k - 1) + T) / k,
			B1 = (ScreenToWorldY(Y) * (k - 1) + B) / k;
		L = L1;
		R = R1;
		T = T1;
		B = B1;
	}

};
