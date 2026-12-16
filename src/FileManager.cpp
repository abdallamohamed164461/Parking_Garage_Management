/*
 * File:    FileManager.cpp
 * Author:  Ahmed Hussin
 * Purpose: Save and load the complete parking garage state (text file).
 */
#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

// بتتأكد إن اللوحة سليمة: من 1 لـ 15 حرف، حروف كبيرة وأرقام وشرطة بس
// (الـ Garage بيحوّل كل اللوحات لحروف كبيرة قبل ما يخزنها)
static bool isGoodPlate(const char *plate)
{
    int len = strlen(plate);
    if (len < 1 || len >= PLATE_LEN) // فاضية أو أطول من 15
        return false;
    for (int i = 0; i < len; i++)
    {
        char ch = plate[i];
        bool isCapital = (ch >= 'A' && ch <= 'Z');
        bool isDigit = (ch >= '0' && ch <= '9');
        bool isDash = (ch == '-');
        if (!isCapital && !isDigit && !isDash) // حرف غريب
            return false;
    }
    return true;
}

// بتفضّي الأماكن الأربعة كلها
// (ParkingArray مفيهاش clear، فبنمسح كل مكان لوحده بـ removeAt)
static void clearAll(ParkingArray &zoneA, Stack &zoneB,
                     Queue &waiting, LinkedList &history)
{
    Car temp;
    for (int i = 0; i < zoneA.getCapacity(); i++)
        zoneA.removeAt(i, temp); // لو المكان فاضي بترجع false وعادي
    zoneB.clear();
    waiting.clear();
    history.clear();
}

// بتفضّي كل حاجة وبترجع false (بنستخدمها لما الملف يطلع بايظ)
static bool failLoad(ParkingArray &zoneA, Stack &zoneB,
                     Queue &waiting, LinkedList &history)
{
    clearAll(zoneA, zoneB, waiting, history);
    return false;
}

// بتكتب حالة الجراج كلها في ملف نصي، وبترجع false لو الملف مفتحش أو الكتابة فشلت
bool FileManager::saveAll(const char *filename,
                          const ParkingArray &zoneA,
                          const Stack &zoneB,
                          const Queue &waiting,
                          const LinkedList &history)
{
    // بنكتب في ملف مؤقت الأول عشان لو حصلت مشكلة الملف القديم ما يبوظش
    string tempFile = string(filename) + ".tmp";
    ofstream out(tempFile.c_str()); // بنفتح الملف المؤقت للكتابة
    if (!out.is_open())             // لو مفتحش
        return false;

    Car c;         // عربية مؤقتة بنقرا فيها من الهياكل
    int taken = 0; // عدد الأماكن المشغولة
    for (int i = 0; i < zoneA.getCapacity(); i++)
    {
        if (zoneA.getAt(i, c)) // لو المكان ده فيه عربية
            taken++;
    }
    out << "ZONEA " << taken << endl; // بنكتب اسم القسم وعدد العربيات الأول
    for (int i = 0; i < zoneA.getCapacity(); i++)
    {
        if (zoneA.getAt(i, c))                                        // لو المكان مشغول
            out << i << " " << c.plate << " " << c.entryTime << endl; // رقم المكان واللوحة ووقت الدخول
    }

    out << "ZONEB " << zoneB.size() << endl;
    for (int i = 0; i < zoneB.size(); i++)
    {                      // من تحت لفوق
        zoneB.getAt(i, c); // بنجيب العربية اللي في الترتيب ده
        out << c.plate << " " << c.entryTime << endl;
    }

    out << "WAITING " << waiting.size() << endl;
    for (int i = 0; i < waiting.size(); i++)
    { // من أول الطابور لآخره
        waiting.getAt(i, c);
        out << c.plate << " " << c.entryTime << endl;
    }

    Record r; // زيارة مؤقتة
    out << "HISTORY " << history.size() << endl;
    for (int i = 0; i < history.size(); i++)
    { // من الأقدم للأحدث
        history.getAt(i, r);
        out << r.plate << " " << r.entryTime << " " << r.exitTime << " "
            << r.fee << " " << r.zone << endl; // اللوحة ووقت الدخول والخروج والأجرة والـ zone
    }

    out.flush();
    if (out.fail()) // نتأكد إن الكتابة كلها تمت من غير أخطاء
    {
        out.close();
        remove(tempFile.c_str());
        return false;
    }

    out.close(); // نقفل الملف
    if (out.fail())
    {
        remove(tempFile.c_str());
        return false;
    }

    // نبدّل الملف القديم بالملف المؤقت الجديد
    remove(filename);
    if (rename(tempFile.c_str(), filename) != 0)
        return false;

    return true;
}

// بتقرا الملف وتملا الهياكل (اللي لازم تكون فاضية) بـ parkAt / push / enqueue / append
bool FileManager::loadAll(const char *filename,
                          ParkingArray &zoneA,
                          Stack &zoneB,
                          Queue &waiting,
                          LinkedList &history)
{
    clearAll(zoneA, zoneB, waiting, history); // نبدأ بأماكن فاضية عشان مفيش حاجة قديمة تتخلط

    ifstream in(filename); // بنفتح الملف للقراءة
    if (!in.is_open())     // لو الملف مش موجود
        return true;       // ده أول تشغيل، فنسيب كل حاجة فاضية

    string tag; // اسم القسم (ZONEA وكده)
    int n;      // عدد العناصر في القسم
    Car c;
    Record r;

    in >> tag >> n;
    if (in.fail() || tag != "ZONEA" || n < 0) // لو الملف بايظ
        return failLoad(zoneA, zoneB, waiting, history);
    for (int i = 0; i < n; i++)
    {
        int slot;
        in >> slot >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;                     // setw عشان اللوحة متعديش حجم الـ array
        if (in.fail() || slot < 0 || slot >= zoneA.getCapacity() || !isGoodPlate(c.plate)) // لو القراءة فشلت أو المكان برا المدى أو اللوحة غلط
            return failLoad(zoneA, zoneB, waiting, history);
        if (!zoneA.parkAt(slot, c)) // نركن العربية في مكانها، ولو المكان مشغول يبقى الملف بايظ
            return failLoad(zoneA, zoneB, waiting, history);
    }

    // بنقرا بنفس ترتيب الكتابة (من تحت)، فالـ push بيرجّع الـ stack زي ما كان
    in >> tag >> n;
    if (in.fail() || tag != "ZONEB" || n < 0)
        return failLoad(zoneA, zoneB, waiting, history);
    for (int i = 0; i < n; i++)
    {
        in >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;
        if (in.fail() || !isGoodPlate(c.plate))
            return failLoad(zoneA, zoneB, waiting, history);
        if (!zoneB.push(c)) // لو الممر مليان يبقى الملف بايظ
            return failLoad(zoneA, zoneB, waiting, history);
    }

    // بنقرا من أول الطابور، فالـ enqueue بيرجّعه زي ما كان
    in >> tag >> n;
    if (in.fail() || tag != "WAITING" || n < 0)
        return failLoad(zoneA, zoneB, waiting, history);
    for (int i = 0; i < n; i++)
    {
        in >> setw(sizeof(c.plate)) >> c.plate >> c.entryTime;
        if (in.fail() || !isGoodPlate(c.plate))
            return failLoad(zoneA, zoneB, waiting, history);
        if (!waiting.enqueue(c)) // لو الطابور مليان يبقى الملف بايظ
            return failLoad(zoneA, zoneB, waiting, history);
    }

    in >> tag >> n;
    if (in.fail() || tag != "HISTORY" || n < 0)
        return failLoad(zoneA, zoneB, waiting, history);
    for (int i = 0; i < n; i++)
    {
        in >> setw(sizeof(r.plate)) >> r.plate >> r.entryTime >> r.exitTime >> r.fee >> r.zone; // لازم نقرا بنفس ترتيب الكتابة بالظبط
        if (in.fail())
            return failLoad(zoneA, zoneB, waiting, history);
        // اللوحة سليمة، والأجرة رقم من صفر لفوق (بيرفض nan و inf كمان)، والـ zone حرف A أو B أو Q
        if (!isGoodPlate(r.plate) ||
            !(r.fee >= 0 && r.fee < 1000000000.0) ||
            (r.zone != 'A' && r.zone != 'B' && r.zone != 'Q'))
            return failLoad(zoneA, zoneB, waiting, history);
        if (!history.append(r)) // نضيف الزيارة في آخر السجل
            return failLoad(zoneA, zoneB, waiting, history);
    }

    in.close();
    return true;
}