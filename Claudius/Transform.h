#pragma once

struct Vector2
{
	int x{};
	int y{};

	bool operator==(const Vector2& rhs) const;
};

struct Transform
{
	Transform();
	Transform(const Transform& rhs);
	
	Vector2 position{};
	void SetPosition(const int x, const int y);
	Vector2 GetPosition();
	void ChangePosition(const int x, const int y);

	float GetX();
	float GetY();
};