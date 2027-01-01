#include "Session.hpp"
#include <iostream>
#include <cerrno>
#include <cstdlib>
#include <limits>
#include <sstream>
namespace {
    //برای در اصل کنترل کردن ورودی ها و خوندن اعداد پیاده سازی میشه 
bool readInt(std::istream& in, int& value){

std::string token;

if (!(in >> token)) return false;
//این دو ورودی بالا در اصل توکن رو به صورت استرینگ میگیرن ورودی رو میریزن تو تکن 

//اینجا اند به اخر اشاره داره مکانی که اعداد تموم شدن و پایینیشم برای نمایش ارور هاست 
char* end = nullptr;
errno = 0;


const long long parsed = std::strtoll(token.c_str(), &end, 10);


if (*end != '\0' || errno == ERANGE ||
    parsed < std::numeric_limits<int>::min() ||
    parsed > std::numeric_limits<int>::max()) {
    return false;
}

 value = static_cast<int>(parsed);
 return true;
 

}

//اینم تابع کمکی برای خوندن اعدا اعشاری هستش د راصل 
bool readDouble(std::istream& in,int& value){

    //برای بررسی تعنبار ورودی هستش مثل تابع بالایی
    std::string token;

    if(!(in >> token)){
        return false;
    }

    //این قسمت در اصل تبدیل استرینگ به اعداد اعشاری هستش 
    char* end = nullptr;
    value = std::strtod(token.c_str(),&end);

    //اینم شرط درستی کار کردن تابع هستش 
    return *end == '\0';

}
//ببینید کل کار کرد این تابع برای اینه که بررسی بکنه ایا به توکن اخر رسیدیم یا نه منظور هم از توکن همون ورودی ها و دستورات هستش  
bool atEnd(std::istream& in) {
    std::string extra;
    return !(in >> extra);
}
//این تابع هم برای اینه که یه وقت کار بر یه خط خالی نده و برنامه کرش کنه 

bool nextLine(std::istream& in,std::istringstream& fields){
    std::string line;
    while (std::getline(in,line))
    {
        if (line.find_first_not_of(" \t\r") != std::string::npos)
        {
            fields.clear();
            fields.str(line);
            return true;
        }
        
    }
    return false;
    
}

}

bool session::load(std::istream& in,std::string& error){
    
}

