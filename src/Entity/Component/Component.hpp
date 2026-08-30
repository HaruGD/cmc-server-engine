#pragma once

class Entity;

class Component {
public:
	Component(Entity* parent) : m_parent(parent) {}
	~Component() = default;

	virtual void init() {}
	virtual void tick() {}

public:
	Entity* m_parent;
};