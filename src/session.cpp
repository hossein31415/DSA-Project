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
    
//فیلدس در اصل همون نماینده خط به خط هست و in کل ورودی رو میگیره 
    std::istringstream fields;

    int nodeCount = 0;
    int edgeCount = 0;

    //اینجا در اصل خط اول رو بررسی میکنه و مقدار دهی های گره ها و یال ها رو میده در ضمن ارور ها و مشکلات ورودی رو هم داره هندل میکنه با توابع کمکی که نوشتم 
    if (!nextLine(in, fields) || !readInt(fields, nodeCount) ||
    !readInt(fields, edgeCount) || !atEnd(fields) ||
    nodeCount < 0 || edgeCount < 0) {
    error = "invalid header";
    return false;
    }


    //از اینجا به بعد وارد خط بعدی میشیم یعنی قرار دادن گره ها و یا راس ها تو گراف 
    if (nodeCount > 0)
    {
        if (!nextLine(in,fields))
        {
            error =  "missing node numbers";

            return false;
        }
        
        for (int i = 0; i < nodeCount; i++)
        {
            int adad = 0;

            if (!readInt(fields,adad) || !graph_.addNode(adad))
            {
                error = "invalid or duplicate node number";

                return false;
            }
            
        }
        

        if (!atEnd(fields))
        {
            error = "too many node numbers";

            return false;
        }
        
    }
    //حالا میریم سراغ اضافه کردن هزینه ها و یال های گرافمون که میشه همون خیابون ها 
    for (int i = 0; i < edgeCount; i++)
    {
        int u = 0 , v = 0 , cost = 0;

        if (!nextLine(in, fields) || !readInt(fields, u) || !readInt(fields, v) ||
            !readInt(fields, cost) || !atEnd(fields) || !graph_.addEdge(u, v, cost)) {
            error = "invalid street #" + std::to_string(i + 1);
            return false;
        }
        
    }
    
    return true;
}

std::string session::result(){
    //قراره بهترین انتخابا در این لینکد لیست یه طرفه باشه یا همین داینامیک لیسته 
    DynamicList<int> best;
    
    //این متد ها رو قراره هم تیمیم در اصل اضافه بکنه و در نهایت که مرج بدیم درست بشه 
    graph_.bestCafes(participants_ , best);

    if (best.isEmpty())
    {
        return "None";
    }

    std::string text;

    for (auto item = best.head();item != nullptr; item = item->next)
    {
        if (!text.empty())
        {
            text += ' ';
        }
        text += std::to_string(item->value);
        
    }
    return text;
    
    
}

