
#ifndef DEC_VARIANT_ONE_WAY_BOOL
#define DEC_VARIANT_ONE_WAY_BOOL

#include <string>

struct OneWayBool{
    /*
    A Simple struct which share the same behaviour with bool
    Yet if the class used as a condition, the val will be filped
    This struct was design for a one-way-checker
    */
public:
    OneWayBool(bool _nv = false) 
        : _origin_val(_nv){

        this->_val = _nv;
    }
    ~OneWayBool(){}
    inline OneWayBool operator=(bool& _v){
        OneWayBool _new_b(_v);
        return  _new_b;
    }
    inline OneWayBool operator=(OneWayBool& _v){
        return  _v;
    }
    inline bool operator==(const OneWayBool& _bool){
        return this->_val == _bool._val;
    }
    inline bool operator!=(const OneWayBool& _bool){
        return this->_val != _bool._val;
    }
    inline bool operator==(const bool& _bool){
        return this->_val == _bool;
    }
    inline bool operator!=(const bool& _bool){
        return this->_val != _bool;
    }
    inline explicit operator bool(){
        bool old_val = this->_val;
        this->_val = false;
        return old_val;
    }

    inline bool get() const{
        return this->_val;
    }
private:
    bool _val;
    const bool _origin_val;

};

namespace std {
    inline std::string to_string(OneWayBool const &ow_bool) {
        if(ow_bool.get()){
            return  "true";    
        }else {
            return "false";
        }
    }
}


#endif