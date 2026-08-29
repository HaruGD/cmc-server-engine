#pragma once

#include "Common.h"
#include <nlohmann/json.hpp>
#include <variant>

using DynamicValue = std::variant <
	int32_t,
	int64_t,
	float,
	double,
	bool,
	std::string
>;

class DynamicContainer {
public:
	template<typename T>
	void set(const std::string& name, T&& value) {
		m_values[name] = std::forward<T>(value);
	}

	template<typename T>
	T* get(const std::string& name) {
		auto it = m_values.find(name);
		if (it == m_values.end()) {
			return nullptr;
		}

		return std::get_if<T>(&it->second);
	}

	template<typename T>
	const T* get(const std::string& name) const {
		auto it = m_values.find(name);
		if (it == m_values.end()) {
			return nullptr;
		}

		return std::get_if<T>(&it->second);
	}

	template<typename T>
	T getOr(const std::string& name, const T& defaultValue) const {
		auto* value = get<T>(name);
		return value ? *value : defaultValue;
	}

	const auto& values() const { return m_values; }

	bool contains(const std::string& name) const {
		return m_values.contains(name);
	}

	void remove(const std::string& name) {
		m_values.erase(name);
	}

	void clear() {
		m_values.clear();
	}

	nlohmann::json toJson() const {
		nlohmann::json result = nlohmann::json::object();

		for (const auto& [name, value] : m_values) {
			nlohmann::json entry;

			std::visit([&](const auto& v) {
				using T = std::decay_t<decltype(v)>;

				if constexpr (std::is_same_v<T, int32_t>) {
					entry["type"] = "int32";
				}
				else if constexpr (std::is_same_v<T, int64_t>) {
					entry["type"] = "int64";
				}
				else if constexpr (std::is_same_v<T, float>) {
					entry["type"] = "float";
				}
				else if constexpr (std::is_same_v<T, double>) {
					entry["type"] = "double";
				}
				else if constexpr (std::is_same_v<T, bool>) {
					entry["type"] = "bool";
				}
				else if constexpr (std::is_same_v<T, std::string>) {
					entry["type"] = "string";
				}

				entry["value"] = v;
			}, value);

			result[name] = std::move(entry);
		}

		return result;
	}

	void fromJson(const nlohmann::json& json) {
		m_values.clear();

		for (auto it = json.begin(); it != json.end(); ++it) {
			const std::string& name = it.key();
			const auto& entry = it.value();

			if (!entry.contains("type") || !entry.contains("value")) continue;

			std::string type = entry["type"].get<std::string>();
			const auto& value = entry["value"];

			if (type == "int32") {
				set(name, value.get<int32_t>());
			}
			else if (type == "int64") {
				set(name, value.get<int64_t>());
			}
			else if (type == "float") {
				set(name, value.get<float>());
			}
			else if (type == "double") {
				set(name, value.get<double>());
			}
			else if (type == "bool") {
				set(name, value.get<bool>());
			}
			else if (type == "string") {
				set(name, value.get<std::string>());
			}
		}
	}

	bool operator==(const DynamicContainer& other) const {
		return m_values == other.m_values;
	}

private:
	std::unordered_map<std::string, DynamicValue> m_values;
};