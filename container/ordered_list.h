#pragma once

#include <vector>
#include <map>
#include <iostream>
#include <assert.h>

template <typename T>
class ordered_list{
private:
    struct Arrow{
        T* front = nullptr;
        T* self = nullptr;
        T* back = nullptr;
        Arrow(T* f = nullptr, T* s = nullptr, T* b = nullptr){
            front = f;
            self = s;
            back = b;
        }
    };
    std::map<T*,Arrow> storage;
    T* front = nullptr;
    T* back = nullptr;

public:
    inline void move_to_front(T* item){
        if(!storage.contains(item)){
            push_front(item);
        }else{
            if(front != item){
                T* it_f = storage[item].front;
                T* it_b = storage[item].back;

                if(it_b != nullptr){
                    storage[it_f].back = it_b;
                    storage[it_b].front = it_f;
                }else{
                    storage[it_f].back = nullptr;
                    back = it_f;
                }

                storage[item].front = nullptr;
                storage[item].back = front;
                storage[front].front = item;

                front = item;

            }
        }
    }
    inline void move_to_back(T* item){
        if(!storage.contains(item)){
            push_back(item);
        }else{
            if(back != item){
                T* it_f = storage[item].front;
                T* it_b = storage[item].back;

                if(it_f != nullptr){            
                    storage[it_f].back = it_b;
                    storage[it_b].front = it_f; 
                }else{
                    storage[it_b].front = nullptr;
                    front = it_b;
                }

                storage[item].front = back;
                storage[item].back = nullptr;
                storage[back].back = item;
                back = item;




            }
        }
    }
    inline void push_back(T* item){
        assert(item != nullptr);
        if(back == nullptr){
            front = item;
            back = item;
            storage.emplace(item,Arrow(nullptr,item,nullptr));
        }else{
            storage.emplace(item,Arrow(back,item,nullptr));
            storage[back].back = item;
            back = item;
        }
    }
    inline void push_front(T* item){
        assert(item != nullptr);
        if(front == nullptr){
            front = item;
            back = item;
            storage.emplace(item,Arrow(nullptr,item,nullptr));
        }else{
            storage.emplace(item,Arrow(nullptr,item,front));
            storage[front].front = item;
            front = item;
        }
    }


    void erase(T* p_ptr){
        if(storage.contains(p_ptr)){
            T* d_front = storage[p_ptr].front;
            T* d_back = storage[p_ptr].back;
            if(d_front == nullptr && d_back != nullptr){
                storage[d_back].front = nullptr;
                front = d_back;
            }
            if(d_front != nullptr && d_back == nullptr){
                storage[d_front].back = nullptr;
                back = d_front;
            }
            if(d_front != nullptr && d_back != nullptr){
                storage[d_front].back = d_back;
                storage[d_back].front = d_front;
            }
            storage.erase(p_ptr);
        }
    }

    class Iterator {
    private:
        T* current;
        std::map<T*, Arrow>* storage;

    public:
        Iterator(T* start, std::map<T*, Arrow>* storage) : current(start), storage(storage) {}

        inline T* operator*() { return current; }
        inline Iterator& operator++() {
            auto it = storage->find(current);
            if (it != storage->end()) {
                current = it->second.back;
            } else {
                current = nullptr;
            }
            return *this;
        }
        inline bool operator!=(const Iterator& other) const { return current != other.current; }
    };

    Iterator begin() { return Iterator(front, &storage); }
    Iterator end() { return Iterator(nullptr, &storage); }

    inline std::vector<T*> get_vector(){
        std::vector<T*> ret;
        for(auto it = this->begin(); it != this->end(); ++it){
            ret.push_back(*it);
        }
        return ret;
    }

    inline int size(){
        int ret = 0;
        for(T* it : *this){
            ret++;
        }
        return ret;
    }
};