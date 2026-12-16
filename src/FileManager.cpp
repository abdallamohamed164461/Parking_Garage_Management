#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include <iostream>
#include <cstring>
#include "Car.h"
using namespace std;

class LinkedList {
private:
    struct Node {
        Record data;   // الزيارة اللي النود شايلاها
        Node*  next;   // مؤشر بيشاور على النود اللي بعدها
        Node(const Record& r) : data(r), next(nullptr) {}   // constructor بياخد Record وبيحطه في data، وبيخلي next بـ null
    };
    Node* head;   // بيشاور على أول نود (أقدم زيارة)
    Node* tail;   // بيشاور على آخر نود، عشان نضيف في الآخر من غير ما نلف على القايمة
    int   count;  // عدد النودز اللي في القايمة، بيتحدث مع كل إضافة وحذف

public:
    LinkedList(){   // constructor بتاع القايمة
        head = NULL;   // القايمة بتبدأ فاضية فمفيش head
        tail = NULL;   // ومفيش tail
        count = 0;     // وعدد الزيارات صفر
    }

    ~LinkedList(){   // destructor بيتنادى لوحده لما الـ object يخلص
        clear();     // بينادي clear() اللي بتمسح كل النودز عشان مفيش memory leak
    }

    // بنمنع نسخ القايمة بـ copy constructor والـ =
    // لأن النسخ هينسخ المؤشرات بس، والاتنين هيمسحوا نفس النودز مرتين
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const {   // const يعني الدالة بتقرا بس ومش بتغير حاجة
        return head == NULL;   // لو الـ head بـ null يبقى القايمة فاضية
    }

    int size() const {
        return count;   // بترجع عدد الزيارات على طول من غير ما نلف
    }

    // بتضيف زيارة في آخر القايمة
    bool append(const Record& r){
        Node* newNode = new Node(r);   // بنعمل نود جديدة فيها الزيارة
        if(isEmpty()){                 // لو القايمة فاضية
            head = newNode;            // النود دي هي أول نود
            tail = newNode;            // وهي كمان آخر نود
        }
        else{
            tail->next = newNode;      // آخر نود قديمة تشاور على الجديدة
            tail = newNode;            // والـ tail ينقل على الجديدة
        }
        count++;                       // العدد زاد واحد
        return true;
    }

    // بتحذف الزيارة اللي في الترتيب index (0 يعني أقدم واحدة)، وبترجع false لو الرقم غلط
    bool removeAt(int index){
        if(index < 0 || index >= count)   // لو الرقم غلط أو القايمة فاضية
            return false;

        Node* del;                        // هنحط فيه النود اللي هتتمسح
        if(index == 0){                   // لو بنحذف أول نود
            del = head;                   // نحفظها قبل ما نحرك الـ head
            head = head->next;            // الـ head يروح للنود اللي بعدها
            if(head == NULL)              // لو مكانش فيه غير نود واحدة، القايمة بقت فاضية
                tail = NULL;              // فلازم نصفّر الـ tail كمان
        }
        else{
            Node* temp = head;            // بنبدأ نلف من الأول
            for(int i = 0; i < index - 1; i++){
                temp = temp->next;        // بنمشي لحد النود اللي قبل المطلوبة
            }
            del = temp->next;             // النود اللي هتتحذف
            temp->next = del->next;       // نوصّل اللي قبلها باللي بعدها، فهي خرجت من السلسلة
            if(del == tail)               // لو اللي حذفناها كانت آخر نود
                tail = temp;              // الـ tail ينقل على اللي قبلها
        }
        delete del;                       // نمسح النود من الذاكرة
        count--;                          // العدد نقص واحد
        return true;
    }

    // بتحذف أول زيارة لوحة عربيتها زي اللي بعتهالها، وبترجع false لو ملقتهاش
    bool removeByPlate(const char* plate){
        Node* prev = NULL;                // بيشاور على النود اللي قبل اللي بنفحصها
        Node* temp = head;                // بنبدأ نفحص من الأول
        while(temp != NULL){
            if(strcmp(temp->data.plate, plate) == 0){   // لو اللوحة متطابقة
                if(prev == NULL)          // لو دي أول نود
                    head = temp->next;    // الـ head يروح للتانية
                else
                    prev->next = temp->next;   // نوصّل اللي قبلها باللي بعدها
                if(temp == tail)          // لو دي آخر نود
                    tail = prev;          // الـ tail ينقل على اللي قبلها
                delete temp;              // نمسح النود
                count--;                  // العدد نقص واحد
                return true;
            }
            prev = temp;                  // نتحرك خطوة لقدام
            temp = temp->next;
        }
        return false;                     // وصلنا للآخر ومالقيناش اللوحة
    }

    // بتطبع كل زيارات اللوحة دي وبترجع عددهم
    int search(const char* plate) const {
        int found = 0;                    // عداد للزيارات اللي لقيناها
        int index = 0;                    // ترتيب النود في القايمة
        Node* temp = head;
        while(temp != NULL){
            if(strcmp(temp->data.plate, plate) == 0){   // لو اللوحة متطابقة
                cout << index << ") " << temp->data.plate
                     << "  fee: " << temp->data.fee << endl;   // نطبع الزيارة
                found++;
            }
            temp = temp->next;
            index++;
        }
        return found;
    }

    // بتطبع كل الزيارات من الأقدم للأحدث
    void display() const {
        if(isEmpty()){                    // لو القايمة فاضية نقول كده ونخرج
            cout << "History is empty" << endl;
            return;
        }
        int index = 0;
        Node* temp = head;
        while(temp != NULL){              // بنلف على كل النودز
            cout << index << ") " << temp->data.plate
                 << "  fee: " << temp->data.fee << endl;
            temp = temp->next;
            index++;
        }
    }

    // بتمسح كل النودز وترجع القايمة فاضية
    void clear(){
        while(head != NULL){
            Node* temp = head;            // نحفظ أول نود
            head = head->next;            // الـ head يروح للتانية
            delete temp;                  // نمسح اللي حفظناها
        }
        tail = NULL;                      // القايمة فاضية فمفيش tail
        count = 0;
    }

    // بتجمع أجرة كل الزيارات
    double totalRevenue() const {
        double sum = 0;
        Node* temp = head;
        while(temp != NULL){
            sum = sum + temp->data.fee;   // نزود أجرة كل زيارة
            temp = temp->next;
        }
        return sum;
    }
    // بتنسخ الزيارة اللي في الترتيب index في out (0 يعني أقدم واحدة)
    bool getAt(int index, Record& out) const {
        if(index < 0 || index >= count)   // لو الرقم غلط نرجع false
            return false;
        Node* temp = head;
        for(int i = 0; i < index; i++){
            temp = temp->next;            // نمشي لحد المكان المطلوب
        }
        out = temp->data;                 // ننسخ الزيارة
        return true;
    }
};

#endif