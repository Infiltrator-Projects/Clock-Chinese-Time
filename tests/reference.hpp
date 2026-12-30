// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cmath>
#include <chrono>
#include <numbers>
#include <bitset>
#include <string>
#include <cstdint>
using S=std::string;
using Time=std::int64_t;
struct Input { Time time; int offset; double north,east; bool fine,vertical; };
constexpr Time day=86400000000LL, second=1000000;
Time mod(Time t,Time unit) {return (t%unit+unit)%unit;}
Time floor_div(Time t,Time unit) {return t/unit-(t%unit<0);}
S pad(Time n,int width=2){
    auto t=std::to_string(n);
    while(int(t.size())<width) t.insert(t.begin(),'0');
    return t;
}
S hms(Time s,Input x) {
    const char sep=x.vertical?'\n':':';
    return pad(s/3600)+sep+pad(s/60%60)+(x.fine?sep+pad(s%60):"");
}

S reading(Input x) {
    [[maybe_unused]] const S gap=x.vertical?"\n":" ",dot=x.vertical?"\n":" · ",sep=x.vertical?"\n":":";
    [[maybe_unused]] const Time local=mod(x.time%day+second*x.offset,day);
    const S animal[]={"Zǐ","Chǒu","Yín","Mǎo","Chén","Sì","Wǔ","Wèi","Shēn","Yǒu","Xū","Hài"};
    auto h=local/(3600*second);
    S branch=animal[(h+1)%24/2];
    if(!x.fine) return branch+gap+(x.vertical?"Hour":"hour");
    return branch+(x.vertical?"\n":", ")+(h%2?"first half":"second half");
}
