#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// بتكتب حالة الجراج كلها في ملف نصي، وبترجع false لو الملف مفتحش
bool FileManager::saveAll(const char* filename,
                          const ParkingArray& zoneA,
                          const Stack& zoneB,
                          const Queue& waiting,
                          const LinkedList& history)
{
    ofstream out(filename);      // بنفتح الملف للكتابة
    if(!out.is_open())           // لو مفتحش
        return false;


    Car c;                       // عربية مؤقتة بنقرا فيها من الهياكل
    int taken = 0;               // عدد الأماكن المشغولة
    for(int i = 0; i < zoneA.getCapacity(); i++){
        if(zoneA.getAt(i, c))    // لو المكان ده فيه عربية
            taken++;
    }
    out << "ZONEA " << taken << endl;    // بنكتب اسم القسم وعدد العربيات الأول
    for(int i = 0; i < zoneA.getCapacity(); i++){
        if(zoneA.getAt(i, c))            // لو المكان مشغول
            out << i << " " << c.plate << " " << c.entryTime << endl;   // رقم المكان واللوحة ووقت الدخول
    }

    out << "ZONEB " << zoneB.size() << endl;
    for(int i = 0; i < zoneB.size(); i++){    // من تحت لفوق
        zoneB.getAt(i, c);                    // بنجيب العربية اللي في الترتيب ده
        out << c.plate << " " << c.entryTime << endl;
    }


    out << "WAITING " << waiting.size() << endl;
    for(int i = 0; i < waiting.size(); i++){  // من أول الطابور لآخره
        waiting.getAt(i, c);
        out << c.plate << " " << c.entryTime << endl;
    }


    Record r;                                 // زيارة مؤقتة
    out << "HISTORY " << history.size() << endl;
    for(int i = 0; i < history.size(); i++){  // من الأقدم للأحدث
        history.getAt(i, r);
        out << r.plate << " " << r.entryTime << " " << r.exitTime << " "
            << r.fee << " " << r.zone << endl;   // اللوحة ووقت الدخول والخروج والأجرة والـ zone
    }

    out.close();                 // نقفل الملف
    return true;
}

// بتقرا الملف وتملا الهياكل (اللي لازم تكون فاضية) بـ parkAt / push / enqueue / append
bool FileManager::loadAll(const char* filename,
                          ParkingArray& zoneA,
                          Stack& zoneB,
                          Queue& waiting,
                          LinkedList& history)
{
    ifstream in(filename);       // بنفتح الملف للقراءة
    if(!in.is_open())            // لو الملف مش موجود
        return true;             // ده أول تشغيل، فنسيب كل حاجة فاضية

    string tag;                  // اسم القسم (ZONEA وكده)
    int n;                       // عدد العناصر في القسم
    Car c;
    Record r;

  
    in >> tag >> n;
    if(in.fail() || tag != "ZONEA" || n < 0)    // لو الملف بايظ
        return false;
    for(int i = 0; i < n; i++){
        int slot;
        in >> slot >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;   // setw عشان اللوحة متعديش حجم الـ array
        if(in.fail() || slot < 0 || slot >= zoneA.getCapacity())            // لو القراءة فشلت أو المكان برا المدى
            return false;
        zoneA.parkAt(slot, c);   // نركن العربية في مكانها
    }


    // بنقرا بنفس ترتيب الكتابة (من تحت)، فالـ push بيرجّع الـ stack زي ما كان
    in >> tag >> n;
    if(in.fail() || tag != "ZONEB" || n < 0)
        return false;
    for(int i = 0; i < n; i++){
        in >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;
        if(in.fail())
            return false;
        zoneB.push(c);
    }


    // بنقرا من أول الطابور، فالـ enqueue بيرجّعه زي ما كان
    in >> tag >> n;
    if(in.fail() || tag != "WAITING" || n < 0)
        return false;
    for(int i = 0; i < n; i++){
        in >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;
        if(in.fail())
            return false;
        waiting.enqueue(c);
    }


    in >> tag >> n;
    if(in.fail() || tag != "HISTORY" || n < 0)
        return false;
    for(int i = 0; i < n; i++){
        in >> setw(sizeof(r.plate)) >> r.plate >> r.entryTime >> r.exitTime
           >> r.fee >> r.zone;   // لازم نقرا بنفس ترتيب الكتابة بالظبط
        if(in.fail())
            return false;
        history.append(r);       // نضيف الزيارة في آخر السجل
    }

    in.close();
    return true;
}