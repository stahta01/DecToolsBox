#pragma once

#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <vector>

class BaseRule{
public:
    virtual bool is_pass() const{ return true; };
};

struct Condition {
    enum class Type {
        REQUIRED,
        ALTERNATIVE,
    };

private:
    struct Item {
        int group;
        Type type;
        std::shared_ptr<BaseRule> rule;
    };

    std::vector<Item> m_items;
    std::vector<std::pair<Type, bool>> m_last_result;

public:
    Condition() = default;

    Condition(const Condition& other)
        : m_items(other.m_items),
          m_last_result(other.m_last_result)
    {}

    Condition(Condition&& other) noexcept
        : m_items(std::move(other.m_items)),
          m_last_result(std::move(other.m_last_result))
    {}

    Condition& operator=(const Condition& other) {
        if (this != &other) {
            m_items = other.m_items;
            m_last_result = other.m_last_result;
        }
        return *this;
    }

    Condition& operator=(Condition&& other) noexcept {
        if (this != &other) {
            m_items = std::move(other.m_items);
            m_last_result = std::move(other.m_last_result);
        }
        return *this;
    }

    ~Condition() = default;

    inline bool result() {
        clear_result();

        int required_count = 0;
        std::map<int, int> alternative_count;

        bool required_ret = true;
        std::map<int, bool> alternative_ret;

        for (const Item& item : m_items) {
            bool ret = item.rule->is_pass();
            Type type = item.type;

            m_last_result.emplace_back(type, ret);

            switch (type) {
                case Type::REQUIRED:
                    required_count++;
                    if (!ret) required_ret = false;
                    break;
                case Type::ALTERNATIVE:
                    if(alternative_ret[item.group]) alternative_ret[item.group] = 0;
                    alternative_ret[item.group] += 1;

                    if(!alternative_ret.contains(item.group)) alternative_ret.emplace(item.group, false);
                    if(!alternative_count.contains(item.group)) alternative_count.emplace(item.group, false);
                    break;
            }
        }

        if (!required_ret) return false;
        for(auto it : alternative_ret){
            int group = it.first;
            if (!alternative_ret[group] && alternative_count[group] > 0) return false;
        }

        return true;
    }

    inline explicit operator bool() {
        return result();
    }

    template<typename T>
    Condition& add_required(const T& p_rule) {
        static_assert(std::derived_from<T, BaseRule>, "T must be derived from BaseRule");
        m_items.push_back({ -1, Type::REQUIRED, std::make_shared<T>(p_rule)});
        return *this;
    }

    template<typename T>
    Condition& add_alternative(int p_group, const T& p_rule) {
        static_assert(std::derived_from<T, BaseRule>, "T must be derived from BaseRule");
        m_items.push_back({ p_group, Type::ALTERNATIVE, std::make_shared<T>(p_rule)});
        return *this;
    }

    inline Condition& clear() {
        std::vector<Item>().swap(m_items);
        return *this;
    }

    inline Condition& clear_result() {
        std::vector<std::pair<Type, bool>>().swap(m_last_result);
        return *this;
    }

    inline const std::vector<std::pair<Type, bool>>& get_last_record() const {
        return m_last_result;
    }
};
