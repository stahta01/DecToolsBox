#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <mutex>
#include <ostream>


#include <source_location>
#include <sstream>
#include <chrono>
#include <string>

#if !_HAS_CXX20
namespace std{
    class source_location{
    public:
        std::string file_name() const;
        uint_least32_t line() const;
        static source_location current();
    };
}
#endif

namespace DecToolsBox{


struct CallerInfo{
public:
    CallerInfo(const std::source_location location){
        std::string file_name = location.file_name();
        file_name = file_name.replace(0,file_name.rfind("/")+1,"");
        std::stringstream ss;
        ss << file_name <<  ":" << std::to_string(location.line());
        _func_n = ss.str();
    };
    std::string _func_n;
};


inline CallerInfo GetCallerInfo(const std::source_location location =
                    std::source_location::current()){
    return CallerInfo(location);
};


inline std::string GetSystemTime(){
    static std::string time_str;
    const auto now = std::chrono::system_clock::now();
    const auto now_c = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm;
    #ifdef _MSC_VER
        localtime_s(&local_tm, &now_c);
    #else
        local_tm = *std::localtime(&now_c);
    #endif
    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%H:%M:%S");
    time_str = oss.str();
    return time_str.c_str();
};

inline const std::string to_upper_case(std::string p_str){
    std::string ret = p_str;
    std::transform(ret.begin(), ret.end(), ret.begin(), ::toupper);
    return ret;
};
	

enum class Flag{
    FLAG__END,
};

class Messenger{
private:
    std::vector<std::function<void(std::string)>> m_additional_actions;
public:
    Messenger(std::string p_color_prefix, std::string p_color_suffix, std::string p_type = "DEBUG")
    : m_color_preffix(p_color_prefix)
    , m_color_suffix(p_color_suffix)
    , m_type(p_type){};
    ~Messenger(){};

    inline void add_additional_action(std::function<void(std::string)> p_action){
        m_additional_actions.push_back(p_action);
        //std::cout << "size : " << std::to_string(m_additional_actions.size()) << std::endl;
    };

   friend Messenger& operator<<(Messenger& p_self, Flag p_flag) {
        switch (p_flag){
            case Flag::FLAG__END:{
                p_self.print();
                break;
            }
        }
        return p_self;
    }
    friend Messenger& operator<<(Messenger& p_self, CallerInfo caller_info) {
        std::string caller_str(caller_info._func_n);

        #ifdef __APPLE__
            int last_slash_pos = caller_str.find_last_of("/");
        #elif _WIN32
            int last_slash_pos = caller_str.find_last_of("\\");
        #elif __linux__
           int last_slash_pos = caller_str.find_last_of("/");
        #endif

        p_self.m_caller = caller_str.substr(last_slash_pos + 1);

        return p_self;
    }
    friend Messenger& operator<<(Messenger& p_self, bool p_data) {
        if(p_data){
            p_self.m_stream << "true";
        }else{
            p_self.m_stream << "false";
        }
        return p_self;
    }
    friend Messenger& operator<<(Messenger& p_self, char p_data) {
        std::string str = std::string(1,p_data);
        p_self.m_stream << str;
        return p_self;
    }
    friend Messenger& operator<<(Messenger& p_self, int p_data) {
        std::string str = std::to_string(p_data);
        p_self.m_stream << str;
        return p_self;
    }
    friend Messenger& operator<<(Messenger& p_self, std::string p_data) noexcept {
        std::string str = p_data;
        p_self.m_stream << str;
        return p_self;
    }
    
    template<typename  T>
    friend Messenger& operator<<(Messenger& p_self, T p_data) {
        if constexpr (std::is_convertible_v<T, std::string>){
            p_self.m_stream << std::string(p_data);
        }else{
            p_self.m_stream << std::to_string(p_data);
        }
        return p_self;
    }

    inline void set_output(std::ostream* p_out){
        m_out = p_out;
    }
private:
    std::stringstream m_stream;

    std::ostream* m_out = &std::cout;

    std::string m_color_preffix;
    std::string m_color_suffix;

    std::string m_type;
    std::string m_caller;

    inline void init(){
        m_stream = std::stringstream("");
        m_caller = "";
    }
    inline void print(){
        std::string ret;
        ret += "[";
        ret += m_type;
        ret += "]";

        int padding_space_count1 = 10 - ret.length();
        for(int i = 0; i < padding_space_count1; i++){
            ret += " ";
        }

        ret += "[";
        ret += GetSystemTime();
        ret += "]";

        int padding_space_count2 = 21 - ret.length();
        for(int i = 0; i < padding_space_count2; i++){
            ret += " ";
        }

        if(m_caller != ""){
            ret += "[";
            ret += m_caller;
            ret += "]";
        }else{
            ret += " ";
        }

        int padding_space_count3 = 50 - ret.length();
        for(int i = 0; i < padding_space_count3; i++){
            ret += " ";
        }

        ret += "|";

        ret += m_stream.str();

        *m_out << m_color_preffix << ret << m_color_suffix << std::endl;
        
        for(std::function<void(std::string)> action : m_additional_actions){
            action(ret);
        }

        init();

    }
};

class DebugMessenger : public Messenger{
public:
    DebugMessenger() 
    : Messenger("\033[34m", "\033[0m", "DEBUG"){};
    ~DebugMessenger(){}
};

class InfoMessenger : public Messenger{
public:
    InfoMessenger() 
    : Messenger("\033[0m", "\033[0m", "INFO"){};
    ~InfoMessenger(){}
};

class ErrorMessenger : public Messenger{
public:
    ErrorMessenger() 
    : Messenger("\033[1;31m", "\033[0m", "ERROR"){};
    ~ErrorMessenger(){}
};

class SuccessMessenger : public Messenger{
public:
    SuccessMessenger() 
    : Messenger("\033[32m", "\033[0m", "SUCCESS"){};
    ~SuccessMessenger(){}
};

inline DebugMessenger& debug_messenger(){
    static DebugMessenger msg;
    return msg;
}

inline InfoMessenger& info_messenger(){
    static InfoMessenger msg;
    return msg;
}

inline ErrorMessenger& error_messenger(){
    static ErrorMessenger msg;
    return msg;
}

inline SuccessMessenger& success_messenger(){
    static SuccessMessenger msg;
    return msg;
}


}

#define DEBUG_BIND_ACTION(P_ACTION) DecToolsBox::debug_messenger().add_additional_action(P_ACTION)
#define INFO_BIND_ACTION(P_ACTION) DecToolsBox::info_messenger().add_additional_action(P_ACTION)
#define ERROR_BIND_ACTION(P_ACTION) DecToolsBox::error_messenger().add_additional_action(P_ACTION)
#define SUCCESS_BIND_ACTION(P_ACTION) DecToolsBox::success_messenger().add_additional_action(P_ACTION)

#define DEBUG_MSG(P_ARGS) DecToolsBox::debug_messenger() << DecToolsBox::GetCallerInfo(std::source_location::current())  << P_ARGS << DecToolsBox::Flag::FLAG__END
#define INFO_MSG(P_ARGS) DecToolsBox::info_messenger() << DecToolsBox::GetCallerInfo(std::source_location::current())  << P_ARGS << DecToolsBox::Flag::FLAG__END
#define ERROR_MSG(P_ARGS) DecToolsBox::error_messenger() << DecToolsBox::GetCallerInfo(std::source_location::current())  << P_ARGS << DecToolsBox::Flag::FLAG__END
#define SUCCESS_MSG(P_ARGS) DecToolsBox::success_messenger() << DecToolsBox::GetCallerInfo(std::source_location::current())  << P_ARGS << DecToolsBox::Flag::FLAG__END