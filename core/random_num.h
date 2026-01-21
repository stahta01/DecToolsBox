#ifndef DEC_VARIANT_RANDOM_NUM
#define DEC_VARIANT_RANDOM_NUM

#ifndef DEC_VARIANT_RANDOM_SERVER
    #include <DecToolsBox/server/random_server.h>
#endif

struct RandomNumUniform{
    ///////////////////////////////////////////////////////////////////////
    //  A Simple struct which will get a new Random Number in a range    //
    //  This struct was design for a Simple UID                          //                     
    ///////////////////////////////////////////////////////////////////////
private:
    const int _min;
    const int _max;
    const int _val ;
public:
    inline RandomNumUniform(int min_val = 0, int max_val = 50) 
    : _min(min_val)
    , _max(max_val)
    , _val(RandomServer::Ref()->get_uniform_distr_random_int(min_val, max_val)){
    };
    inline ~RandomNumUniform(){};


    inline const int get(){
        return _val;
    }
    inline bool operator==(const RandomNumUniform& _rc){
        return this->_val == _rc._val;
    }

    friend struct RandomNumGaussian;
};

struct RandomNumNormal{
    ///////////////////////////////////////////////////////////////////////
    //  A Simple struct which will get a new Random Number in a range    //
    //  This struct was design for a Simple UID                          //                     
    ///////////////////////////////////////////////////////////////////////
private:
    const int _mean;
    const int _sigma;
    const int _val ;
public:
    inline RandomNumNormal(double mean, double sigma) 
    : _mean(mean)
    , _sigma(sigma)
    , _val(RandomServer::Ref()->get_normal_distr_random_int(_mean, _sigma)){
    };
    inline ~RandomNumNormal(){};


    inline const int get(){
        return _val;
    }
    inline bool operator==(const RandomNumNormal& _rc){
        return this->_val == _rc._val;
    }
};



#endif