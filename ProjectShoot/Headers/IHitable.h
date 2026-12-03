#pragma once
class Ihitable {
public:
	virtual ~Ihitable() = default;

	virtual void TakeDamage(int damage) = 0;
	virtual int GetHealth() const = 0;
	virtual bool IsDead() const = 0;
};