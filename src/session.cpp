#include "Session.hpp"
#include <iostream>
#include <cerrno>
#include <cstdlib>
#include <limits>
#include <sstream>
namespace ERFAN{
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







}

