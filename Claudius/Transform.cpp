#include "Transform.h"

bool Vector2::operator==(const Vector2& rhs) const
{
	return (this->x == rhs.x && this->y == rhs.y);
}

Transform::Transform() : position()
{
}

Transform::Transform(const Transform& rhs) : position(rhs.position)
{
}

void Transform::SetPosition(const int x, const int y)
{
	position.x = x;
	position.y = y;
}

void Transform::ChangePosition(const int x, const int y)
{
	position.x += x;
	position.y += y;
}

Vector2 Transform::GetPosition()
{
	return position;
}

float Transform::GetX()
{
	return position.x;
}

float Transform::GetY()
{
	return position.y;
}
