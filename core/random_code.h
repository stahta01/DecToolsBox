#ifndef DEC_VARIANT_RANDOM_CODE
#define DEC_VARIANT_RANDOM_CODE


#include <string>

#ifndef DEC_VARIANT_RANDOM_SERVER
    #include <DecToolsBox/server/random_server.h>
#endif

struct RandomCode{
    ///////////////////////////////////////////////////////////////////////////////////////////
    //  A Simple struct which will get a new Random String with number and UpperCase Char    //
    //  This struct was design for a Simple UID                                              //                         
    ///////////////////////////////////////////////////////////////////////////////////////////
private:
    const CodeLength _len;
    const std::string _val ;
public:
    inline RandomCode(CodeLength _l = 20) 
    :  _len(_l) 
    , _val(RandomServer::Ref()->get_uniform_distr_random_code(_l)){};
    inline ~RandomCode(){};


    inline std::string get(){
        return _val;
    }
    inline bool operator==(const RandomCode& _rc){
        return this->_val == _rc._val;
    }
};


#endif