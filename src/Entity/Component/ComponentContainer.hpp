#pragma once

#include "Common.h"
#include "Component.hpp"

class ComponentContainer {
public:
	template<typename T>
	T* addComponent(Entity* parent) {
		auto component = std::make_unique<T>(parent);

		T* ptr = component.get();
		m_components.push_back(std::move(component));

		ptr->init();

		return ptr;
	}

	template<typename T>
	T* getComponent() {
		for (auto& component : m_components) {
			if (auto* ptr = dynamic_cast<T*>(component.get())) {
				return ptr;
			}
		}

		return nullptr;
	}

	void tick() {
		for (auto& component : m_components) {
			component->tick();
		}
	}

private:
	std::vector<std::unique_ptr<Component>> m_components;
};