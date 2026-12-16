/*
 * File:    LinkedList.cpp
 * Author:  Ahmed Hussin
 * Purpose: History log - singly linked list of finished visits (Record).
 */

#include <iostream>
#include <cstring>
#include "LinkedList.h"
using namespace std;

LinkedList::LinkedList(){  // ده constructor for linkedlist
    head = NULL; // كنا بنأهل ال head ب null
    tail = NULL; // كنا بنأهل ال tail ب null
    count = 0; // بنعرف ال count في البدايه ب 0
}
//لما تعمل LinkedList جديدة بتبدأ فاضية
// -------> مفيش head ولا tail وعدد الزيارات صفر



LinkedList::~LinkedList(){ // الـ destructor بيتنادى لوحده لما الـ object يخلص
    clear(); // بينادي clear() اللي بتمسح كل النودز
}

//بنمنع نسخ القايمة بـ copy constructor
// (الـ = delete اتكتبوا في LinkedList.h)
//  LinkedList(const LinkedList&) = delete;
//  LinkedList& operator=(const LinkedList&) = delete;
//  الاتنين ال فوق دول زي بعض بس الفكره ال تحت بتمنع ب =

bool LinkedList::isEmpty() const { // دي علشان اشوف قبل اي عمليه اعملها ال لينكدليست فاضيه ولا لا
    return head == NULL;
}

int LinkedList::size() const { // معناها إن الدالة دي ما بتغيرش حاجة في اللينكدليست بتقرأ بس
    return count;
}

//هنا وصلنا لاول فانكشن الهدف منها اني اضيف نود جديده للينكد ليست بس هتحرك ب head و tail
// الفكره انها لو فاضي اخلي الاتنين يشاةرةا عليها لو ملياته يعني في نودز فعلا اكيد اخر نود يكون ليها tail هخلي ال next بتاعه يشاور علي النود الجديده و بعدينا اخليه يقف علي النود دي

bool LinkedList::append(const Record& r){
    Node* newNode = new Node(r);
    if(isEmpty()){
        head = newNode;
        tail = newNode;
    }
    else{
        tail->next = newNode;
        tail = newNode;
    }
    count++; // ازود لان في نود اتضافت
    return true;
}


bool LinkedList::removeAt(int index){
    if(index < 0 || index >= count) // هنا اول حاجه انا بتأكد ان الرقم ال داخل صح
        return false;

    Node* del; // ده النود ال هلف بيها
    if(index == 0){ // لو كان النود ال هحذفه اول واحد
        del = head;
        head = head->next;
        if(head == NULL)  // ده بس بيتأكد ان نود دي لوحدها ولا في تاني لو لوحدها ف كده ال head ب nuul ف هنخلي ال tail كمان ب null
            tail = NULL;
    }
    else{
        Node* temp = head;
        for(int i = 0; i < index - 1; i++){
            temp = temp->next;
        }
        del = temp->next;
        temp->next = del->next;
        if(del == tail) //tail = temp هنا بس هو بيتأكد لو هي اخر نود يخلي
            tail = temp;
    }
    delete del;
    count--;
    return true;
}


bool LinkedList::removeByPlate(const char* plate){ //الفانكشن دي مسؤولة عن حذف عربية من الـ Linked List باستخدام رقم اللوحة (Plate)
    Node* prev = NULL; // ده مؤشر بيحتفظ بالنود السابقه للنود ال احنا واقفين عندها
    Node* temp = head;  // ده ال هندور بيه
    while(temp != NULL){
        if(strcmp(temp->data.plate, plate) == 0){ //strcmp(): دالة بتقارن بين String وString.
            if(prev == NULL) // هل إحنا بنحذف أول Node في الـ Linked List
                head = temp->next;  // معناه إن temp هي أول Node
            else
                prev->next = temp->next;
            if(temp == tail)
                tail = prev;
            delete temp;
            count--;
            return true;
        }
        prev = temp;
        temp = temp->next;
    }
    return false;
}

//الفانكشن دي مسؤولة عن البحث عن عربية باستخدام رقم اللوحة (Plate)، وبتستقبل رقم اللوحة اللي المستخدم عايز يدور عليه
int LinkedList::search(const char* plate) const {
    int found = 0; //علشان يحسب عدد النتائج اللي اتلاقت
    int index = 0; // علشان يحدد ترتيب كل نود
    Node* temp = head;
    while(temp != NULL){
        if(strcmp(temp->data.plate, plate) == 0){
            cout << index << ") " << temp->data.plate
                << "  fee: " << temp->data.fee << endl;
            found++;
        }
        temp = temp->next;
        index++;
    }
    return found;
}


void LinkedList::display() const {
    if(isEmpty()){
        cout << "History is empty" << endl;
        return;
    }
    int index = 0;
    Node* temp = head;
    while(temp != NULL){
        cout << index << ") " << temp->data.plate
            << "  fee: " << temp->data.fee << endl;
        temp = temp->next;
        index++;
    }
}

// الفانكشن دي مسؤولة عن حذف جميع الـ Nodes الموجودة في الـ Linked List

void LinkedList::clear(){
    while(head != NULL){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = NULL;
    count = 0;
}


double LinkedList::totalRevenue() const {
    double sum = 0;
    Node* temp = head;
    while(temp != NULL){
        sum = sum + temp->data.fee;
        temp = temp->next;
    }
    return sum;
}


bool LinkedList::getAt(int index, Record& out) const {
    if(index < 0 || index >= count)
        return false;
    Node* temp = head;
    for(int i = 0; i < index; i++){
        temp = temp->next;
    }
    out = temp->data;
    return true;
}