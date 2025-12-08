#pragma once
#include <map>
#include <vector>
#include <algorithm>

template <typename KT, typename VT>
class OrderedMap {
private:
    std::vector<KT> m_keys_order;
    std::map<KT, VT> m_data;

public:
    inline OrderedMap() = default;
    inline ~OrderedMap() = default;

    inline OrderedMap(std::initializer_list<std::pair<KT, VT>> p_data) {
        for (auto& it : p_data) {
            m_keys_order.push_back(it.first);
            m_data.emplace(it.first, it.second);
        }
    }

    inline void push_back(const KT& p_key, const VT& p_value) {
        m_keys_order.push_back(p_key);
        m_data.emplace(p_key, p_value);
    }

    inline void erase(const KT& p_key) {
        m_keys_order.erase(
            std::remove(m_keys_order.begin(), m_keys_order.end(), p_key),
            m_keys_order.end()
        );
        m_data.erase(p_key);
    }

    inline bool contains(const KT& p_key){
        return m_data.contains(p_key);
    }

    class Iterator {
    private:
        using VecIt = typename std::vector<KT>::iterator;
        VecIt m_it;
        std::map<KT, VT>* m_data;

    public:
        Iterator(VecIt it, std::map<KT, VT>* data)
            : m_it(it), m_data(data) {}

        std::pair<const KT&, VT&> operator*() const {
            const KT& key = *m_it;
            return { key, (*m_data)[key] };
        }

        std::pair<const KT&, VT&>* operator->() const {
            return &(**this);
        }

        Iterator& operator++() {
            ++m_it;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++m_it;
            return temp;
        }

        bool operator!=(const Iterator& other) const {
            return m_it != other.m_it;
        }
    };

    Iterator begin() { return Iterator(m_keys_order.begin(), &m_data); }
    Iterator end() { return Iterator(m_keys_order.end(), &m_data); }

    inline VT& operator[](size_t index) {
        return m_data[m_keys_order[index]];
    }

    inline VT& operator[](const KT& key) {
        return m_data[key];
    }
};
