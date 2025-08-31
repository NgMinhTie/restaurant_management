#include "main.h"


class imp_res : public Restaurant
{
    class cusTime;
    struct cusQueue;

private:
    struct cusQueue
    {
        customer *Queue;
        int sizeQueue;
    };
    
    struct cusDesk{
        customer *CusAtX;
        int sizeDesk;
    };

    struct customTime{
        cusTime *cusTimeHead;
        cusTime *cusTimeTail;
    };

private:
    cusQueue cusQueue;
    cusDesk cusDesk;
    customTime customTime;
    cusTime *findcus();
    void deletecusTime(cusTime *cusTimeDelete);
    void insertInDesk();
    void reverse(cusTime *head, cusTime *tail);
    void swap(customer *head, customer *tail);
    customer *getPosOfCus(customer *x, int index);
    bool compare(customer *x, customer *y);
    void inssort2(customer *head, int n, int incr, int &numRemove);
    void clearall();
    void deleteCus(cusTime *cusTimeDelete);
    void calculationTotal(int &totalOanLinh,int &totalThuatsu, customer *temp);
    int countNumShellSort(cusTime* max);

public:
    imp_res()
    {
        cusDesk.CusAtX = cusQueue.Queue = nullptr;
        cusQueue.sizeQueue = cusDesk.sizeDesk = 0;
        customTime.cusTimeHead = customTime.cusTimeTail = nullptr;
    };
    void RED(string name, int energy);
    void BLUE(int num);
    void PURPLE();
    void REVERSAL();
    void DOMAIN_EXPANSION();
    void UNLIMITED_VOID();
    void LIGHT(int num);

    ~imp_res()
    {
        clearall(); 
    }

private:
    class cusTime
    {
    public:
        customer *information;
        cusTime *next;
        cusTime *prev;
        bool beDesk;

    public:
        cusTime(customer *information, bool beDesk, cusTime *next = nullptr, cusTime *prev = nullptr)
        {
            this->information = information;
            this->beDesk = beDesk;
            this->next = next;
            this->prev = prev;
        }
        ~cusTime()
        {
            delete information;
        }
    };
};
int imp_res::countNumShellSort(cusTime*max){
    int n = 1;
    customer *t = cusQueue.Queue;
    while (t != max->information)
    {
        n++;
        t = t->next;
    }
    return n;
}
void imp_res::calculationTotal(int &totalOanlinh, int &totalThuatsu, customer *temp){
    if (temp != nullptr)
    {
        if (temp->energy > 0)
            totalThuatsu += temp->energy;
        else if (temp->energy < 0)
            totalOanlinh += temp->energy;

        temp = temp->next;
        while (temp != cusDesk.CusAtX)
        {
            if (temp->energy > 0)
                totalThuatsu += temp->energy;
            else if (temp->energy < 0)
                totalOanlinh += temp->energy;
            temp = temp->next;
        }
    }

    temp = cusQueue.Queue;
    if (temp != nullptr)
    {
        if (temp->energy > 0)
            totalThuatsu += temp->energy;
        else if (temp->energy < 0)
            totalOanlinh += temp->energy;

        temp = temp->next;
        while (temp != cusQueue.Queue)
        {
            if (temp->energy > 0)
                totalThuatsu += temp->energy;
            else if (temp->energy < 0)
                totalOanlinh += temp->energy;
            temp = temp->next;
        }
    }
}

void imp_res::deleteCus(cusTime* cusTimeDelete){
    if (cusTimeDelete == customTime.cusTimeHead)
    {

        cusTime *temp = customTime.cusTimeHead;
        customTime.cusTimeHead = temp->next;
        temp->next->prev = nullptr;
        temp->next = nullptr;
    }
    else if (cusTimeDelete == customTime.cusTimeTail)
    {
        customTime.cusTimeTail = customTime.cusTimeTail->prev;
        customTime.cusTimeTail->next->prev = nullptr;
        customTime.cusTimeTail->prev = nullptr;
    }
    else
    {
        cusTime *temp = customTime.cusTimeHead;
        while (temp != cusTimeDelete)
            temp = temp->next;
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
    }
}
imp_res::cusTime* imp_res::findcus(){
    cusTime *cusTimeDelete = customTime.cusTimeHead;
    int index =0;
    while (index < cusQueue.sizeQueue + cusDesk.sizeDesk&&cusTimeDelete->beDesk!=true)
    {
        if (cusTimeDelete->beDesk == true)
            break;
        cusTimeDelete = cusTimeDelete->next;
        index++;
    }

    if (cusQueue.sizeQueue + cusDesk.sizeDesk == 1)
    {
        customTime.cusTimeHead = customTime.cusTimeTail = nullptr;
    }
    else {
        deleteCus(cusTimeDelete);
    }
    return cusTimeDelete;
}
void imp_res::clearall(){
    
        // while (customTime.cusTimeHead)
        // {
        //     cusTime *temp = customTime.cusTimeHead;
        //     customTime.cusTimeHead = customTime.cusTimeHead->next;
        //     delete temp;
        // }

        this->BLUE(MAXSIZE);
        this->BLUE(MAXSIZE);
}

void imp_res::deletecusTime(cusTime *cusTimeDelete){
    if (cusTimeDelete->beDesk == true)
    {
        if (cusDesk.sizeDesk == 1)
        {
            cusDesk.sizeDesk = 0;
            cusDesk.CusAtX = nullptr;
        }
        else
        {
            customer *customerDelete = cusTimeDelete->information;

            if (customerDelete->energy > 0)
            {
                cusDesk.CusAtX = customerDelete->next;
                customerDelete->prev->next = cusDesk.CusAtX;
                cusDesk.CusAtX->prev = customerDelete->prev;
            }
            else
            {
                cusDesk.CusAtX = customerDelete->prev;
                cusDesk.CusAtX->next = customerDelete->next;
                customerDelete->next->prev = cusDesk.CusAtX;
            }
            cusDesk.sizeDesk--;
        }
    }
    else
    {
        if (cusQueue.sizeQueue == 1)
        {
            cusQueue.sizeQueue = 0;
            cusQueue.Queue = nullptr;
        }
        else
        {
            customer *customerDelete = cusTimeDelete->information;

            customerDelete->next->prev = customerDelete->prev;
            customerDelete->prev->next = customerDelete->next;

            if (customerDelete == cusQueue.Queue)
                cusQueue.Queue = cusQueue.Queue->next;
            cusQueue.sizeQueue--;
        }
    }

    delete cusTimeDelete;
}

void imp_res::insertInDesk(){

    while (cusQueue.sizeQueue != 0 )
    {
        if (cusDesk.sizeDesk == MAXSIZE)
            break;
        customer *newCus = cusQueue.Queue;

        cusTime *temp = customTime.cusTimeHead;
        int index = 0;
        while (index < cusQueue.sizeQueue + cusDesk.sizeDesk)
        {
            if (temp->information == cusQueue.Queue)
            {
                temp->beDesk = 1;
                break;
            }
            temp = temp->next;
            index++;
        }

        if (cusQueue.sizeQueue == 1)
            cusQueue.Queue = nullptr;
        else
        {
            cusQueue.Queue = newCus->next;
            newCus->prev->next = newCus->next;
            newCus->next->prev = newCus->prev;
        }
        cusQueue.sizeQueue--;

        if (cusDesk.sizeDesk == 0)
        {
            newCus->next = newCus->prev = newCus;
        }
        else
        {

            if (cusDesk.sizeDesk >= MAXSIZE / 2)
            {
                customer *tempNode = cusDesk.CusAtX->next;
                int max = abs(newCus->energy - cusDesk.CusAtX->energy);
                while (tempNode != cusDesk.CusAtX)
                {
                    if (abs(newCus->energy - tempNode->energy) > max)
                    {
                        max = abs(newCus->energy - tempNode->energy);
                        cusDesk.CusAtX = tempNode;
                    }
                    tempNode = tempNode->next;
                }
            }

            if (newCus->energy >= cusDesk.CusAtX->energy)
            {
                newCus->next = cusDesk.CusAtX->next;
                cusDesk.CusAtX->next->prev = newCus;
                cusDesk.CusAtX->next = newCus;
                newCus->prev = cusDesk.CusAtX;
            }
            else
            {
                cusDesk.CusAtX->prev->next = newCus;
                newCus->prev = cusDesk.CusAtX->prev;
                newCus->next = cusDesk.CusAtX;
                cusDesk.CusAtX->prev = newCus;
            }
        }
        cusDesk.CusAtX = newCus;
        cusDesk.sizeDesk++;
    }
}
void imp_res:: reverse(cusTime *head, cusTime *tail)
{
    if (head != nullptr && head != tail->next)
    {
        reverse(head->next, tail);
        head->information->print();
    }
}
void imp_res:: swap(customer *head, customer *tail)
{

    customer *temp = new customer();

    head->prev->next = temp;
    head->next->prev = temp;
    temp->next = head->next;
    temp->prev = head->prev;

    tail->prev->next = head;
    tail->next->prev = head;
    head->next = tail->next;
    head->prev = tail->prev;

    temp->prev->next = tail;
    temp->next->prev = tail;
    tail->next = temp->next;
    tail->prev = temp->prev;
    temp->next = nullptr;
    temp->prev = nullptr;
    delete temp;
}
imp_res::customer *imp_res::getPosOfCus(customer *x, int index)
{
    for (int i = 0; i < index; i++)
        x = x->next;
    return x;
}
bool imp_res:: compare(customer *x, customer *y)
{
    if (abs(x->energy) > abs(y->energy))
        return true;
    else if (abs(x->energy) < abs(y->energy))
        return false;

    cusTime *tail = customTime.cusTimeTail;
    while (tail)
    {
        if (tail->information == x)
            return false;
        else if (tail->information == y)
            return true;
        tail = tail->prev;
    }
    return false;
}

void imp_res:: inssort2(customer *head, int n, int incr, int &numRemove)
{
    for (int i = incr; i < n; i += incr)
    {
        for (int j = i; j >= incr; j -= incr)
        {
            customer *customerAtB = this->getPosOfCus(head, j - incr);
            customer *customerAtA = this->getPosOfCus(customerAtB, incr);

            if (compare(customerAtA, customerAtB))
            {
                this->swap(customerAtA, customerAtB);
                if (customerAtB == cusQueue.Queue)
                    cusQueue.Queue = customerAtA;
                if (head == customerAtB)
                    head = customerAtA;
                numRemove++;
            }
            else
                break;
        }
    }
}
    void imp_res::RED(string name, int energy)
{
    if (energy == 0)
        return;
    else if (cusDesk.sizeDesk + cusQueue.sizeQueue >= MAXSIZE * 2)
        return;
    else
    {
        customer *temp = cusDesk.CusAtX;
        if (cusDesk.sizeDesk != 0)
        {
            if (temp->name == name)
                return;
            temp = temp->next;
            while (temp != cusDesk.CusAtX)
            {
                if (temp->name == name)
                    return;
                temp = temp->next;
            }
        }

        temp = cusQueue.Queue;
        if (cusQueue.sizeQueue != 0)
        {
            if (temp->name == name)
                return;
            temp = temp->next;
            while (temp != cusQueue.Queue)
            {
                if (temp->name == name)
                    return;
                temp = temp->next;
            }
        }
    }

    if (cusDesk.sizeDesk == MAXSIZE)
    {
        customer *newCus = new customer(name, energy, nullptr, nullptr);
        if (cusQueue.sizeQueue == 0)
        {
            cusQueue.Queue = newCus;
            cusQueue.Queue->next = cusQueue.Queue;
            cusQueue.Queue->prev = cusQueue.Queue;
        }
        else
        {
            cusQueue.Queue->prev->next = newCus;
            newCus->prev = cusQueue.Queue->prev;
            cusQueue.Queue->prev = newCus;
            newCus->next = cusQueue.Queue;
        }
        cusQueue.sizeQueue++;
        cusTime *newcusTime = new cusTime(newCus, false);
        customTime.cusTimeTail->next = newcusTime;
        newcusTime->prev = customTime.cusTimeTail;
        customTime.cusTimeTail = customTime.cusTimeTail->next;
        return;
    }

    else if (cusDesk.sizeDesk == 0)
    {
        cusDesk.CusAtX = new customer(name, energy, NULL, NULL);
        cusDesk.CusAtX->prev = cusDesk.CusAtX;
        cusDesk.CusAtX->next = cusDesk.CusAtX;
        cusDesk.sizeDesk++;

        customTime.cusTimeTail = customTime.cusTimeHead = new cusTime(cusDesk.CusAtX, true, nullptr, nullptr);
        return;
    }

    if (cusDesk.sizeDesk >= MAXSIZE / 2)
    {

        customer *temp = cusDesk.CusAtX->next;
        int max = abs(energy - cusDesk.CusAtX->energy);
        while (temp != cusDesk.CusAtX)
        {
            if (abs(energy - temp->energy) > max)
            {
                max = abs(energy - temp->energy);
                cusDesk.CusAtX = temp;
            }
            temp = temp->next;
        }
    }

    customer *newCus = new customer(name, energy, nullptr, nullptr);
    if (energy >= cusDesk.CusAtX->energy)
    {

        newCus->next = cusDesk.CusAtX->next;
        cusDesk.CusAtX->next->prev = newCus;
        cusDesk.CusAtX->next = newCus;
        newCus->prev = cusDesk.CusAtX;
    }

    else
    {

        cusDesk.CusAtX->prev->next = newCus;
        newCus->prev = cusDesk.CusAtX->prev;
        newCus->next = cusDesk.CusAtX;
        cusDesk.CusAtX->prev = newCus;
    }
    cusDesk.CusAtX = newCus;
    cusDesk.sizeDesk++;
    cusTime *newcusTime = new cusTime(cusDesk.CusAtX, true);
    customTime.cusTimeTail->next = newcusTime;
    newcusTime->prev = customTime.cusTimeTail;
    customTime.cusTimeTail = customTime.cusTimeTail->next;
    return;
}

void imp_res::BLUE(int num)
{
    int index = 0;
    while (index < num && cusDesk.sizeDesk != 0)
    {
        if (cusDesk.sizeDesk == 0)
            return;
        cusTime *cusTimeDelete = this->findcus();
        this->deletecusTime(cusTimeDelete);
        index+=1;
    }

    this->insertInDesk();
}

void imp_res::PURPLE()
{
    if (cusQueue.sizeQueue <= 1)
        return;

    cusTime *temp = customTime.cusTimeHead;
    cusTime *max = nullptr;
    int index = 0;
    while (index < cusQueue.sizeQueue + cusDesk.sizeDesk)
    {
        if (!temp->beDesk && (max == nullptr || abs(temp->information->energy) >= abs(max->information->energy)))
            max = temp;
        temp = temp->next;
        index++;
    }

    int num = countNumShellSort(max);

    int numRemove = 0;
    for (int i = num / 2; i > 2; i /= 2)
    {
        for (int j = 0; j < i; j++)
        {
            customer *head = this->getPosOfCus(cusQueue.Queue, j);
            inssort2(head, num - j, i, numRemove);
        }
    }
    inssort2(cusQueue.Queue, num, 1, numRemove);
    this->BLUE(numRemove % MAXSIZE);
}
void imp_res::DOMAIN_EXPANSION()
{

    if (cusDesk.sizeDesk == 0)
        return;

    int totalThuatsu = 0;
    int totalOanlinh = 0;
    customer *temp = cusDesk.CusAtX;
    calculationTotal(totalOanlinh, totalThuatsu, temp);

    cusTime *ThuatsuTail = nullptr;
    cusTime *OanlinhTail = nullptr;
    cusTime *ThuatsuHead = nullptr;
    cusTime *OanlinhHead = nullptr;

    cusTime *tempTime = customTime.cusTimeHead;
    int index = 0;
    while( index < cusDesk.sizeDesk + cusQueue.sizeQueue)
    {
        if (tempTime->information->energy > 0)
        {

            if (ThuatsuHead == nullptr)
            {
                ThuatsuHead = tempTime;
                ThuatsuTail = ThuatsuHead;
            }
            else
            {
                ThuatsuTail->next = tempTime;
                ThuatsuTail->next->prev = ThuatsuTail;
                ThuatsuTail = ThuatsuTail->next;
            }
        }
        else
        {
            if (OanlinhHead == nullptr)
            {
                OanlinhHead = tempTime;
                OanlinhTail = OanlinhHead;
            }
            else
            {
                OanlinhTail->next = tempTime;
                OanlinhTail->next->prev = OanlinhTail;
                OanlinhTail = OanlinhTail->next;
            }
        }

        tempTime = tempTime->next;
        index += 1;
    }

    if (OanlinhHead != nullptr)
        OanlinhHead->prev = OanlinhTail->next = nullptr;
    if (ThuatsuHead != nullptr)
        ThuatsuHead->prev = ThuatsuTail->next = nullptr;

    if (abs(totalOanlinh) <= totalThuatsu)
    {
        reverse(OanlinhHead, OanlinhTail);
        while (OanlinhHead != nullptr)
        {
            cusTime *cusTimeDelete;
            cusTimeDelete = OanlinhHead;
            OanlinhHead = OanlinhHead->next;

            this->deletecusTime(cusTimeDelete);
        }

        customTime.cusTimeHead = ThuatsuHead;
        customTime.cusTimeTail = ThuatsuTail;
    }
    else
    {
        reverse(ThuatsuHead, ThuatsuTail);
        while (ThuatsuHead != nullptr)
        {

            cusTime *cusTimeDelete;
            cusTimeDelete = ThuatsuHead;
            ThuatsuHead = ThuatsuHead->next;
            this->deletecusTime(cusTimeDelete);
        }

        customTime.cusTimeHead = OanlinhHead;
        customTime.cusTimeTail = OanlinhTail;
    }

    this->insertInDesk();
}

void imp_res::REVERSAL()
{
    if (cusDesk.sizeDesk <= 1)
        return;

    customer *head = nullptr;
    customer *tail = nullptr;
    customer *customerWarid = cusDesk.CusAtX;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        if (customerWarid->energy > 0)
            break;
        customerWarid = customerWarid->prev;
    }

    head = cusDesk.CusAtX;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        if (head->energy < 0)
            break;
        else
        {
            head = head->prev;
        }
    }

    tail = cusDesk.CusAtX->next;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        if (tail->energy < 0)
            break;
        else
        {
            tail = tail->next;
        }
    }

    if (head->energy < 0 && head != tail)
    {

        for (int i = 0; i < cusDesk.sizeDesk / 2; i++)
        {
            this->swap(head, tail);
            customer *temp = head;
            head = tail;
            tail = temp;
            head = head->prev;
            for (int i = 0; i < cusDesk.sizeDesk; i++)
            {
                if (head->energy < 0)
                    break;
                else
                {
                    head = head->prev;
                }
            }

            if (head == tail)
                break;

            tail = tail->next;
            for (int i = 0; i < cusDesk.sizeDesk; i++)
            {
                if (tail->energy < 0)
                    break;
                else
                {
                    tail = tail->next;
                }
            }
            if (head == tail)
                break;
        }
    }

    head = customerWarid;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        if (head->energy > 0)
            break;
        else
        {
            head = head->prev;
        }
    }

    tail = customerWarid->next;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        if (tail->energy > 0)
            break;
        else
        {
            tail = tail->next;
        }
    }

    if (head->energy > 0 && head != tail)
    {

        for (int i = 0; i < cusDesk.sizeDesk / 2; i++)
        {
            this->swap(head, tail);
            customer *temp = head;
            head = tail;
            tail = temp;
            head = head->prev;
            for (int i = 0; i < cusDesk.sizeDesk; i++)
            {
                if (head->energy > 0)
                    break;
                else
                {
                    head = head->prev;
                }
            }

            if (head == tail)
                break;

            tail = tail->next;
            for (int i = 0; i < cusDesk.sizeDesk; i++)
            {
                if (tail->energy > 0)
                    break;
                else
                {
                    tail = tail->next;
                }
            }
            if (head == tail)
                break;
        }
    }
}
void imp_res::UNLIMITED_VOID()
{
    if (cusDesk.sizeDesk <= 3)
        return;

    int MIN_TOTAL = 2147483647;
    customer *head = nullptr, *tail = nullptr;
    int sizeMAX = 0;
    customer *tempDesk = cusDesk.CusAtX;
    for (int i = 0; i < cusDesk.sizeDesk; i++)
    {
        int TOTAL = 0;
        customer *temporay = tempDesk;
        for (int j = 0; j < cusDesk.sizeDesk; j++)
        {
            if(j<3)
                TOTAL += temporay->energy;
            else 
            {
                TOTAL += temporay->energy;
                if (MIN_TOTAL > TOTAL || MIN_TOTAL == TOTAL && j + 1 >= sizeMAX){
                    head = tempDesk;
                    tail = temporay;
                    sizeMAX = j + 1;
                    MIN_TOTAL = TOTAL;
                }
            }
            temporay = temporay->next;
        }
        tempDesk = tempDesk->next;
    }

    customer *temp = head;
    customer *min = head;
    while (temp != tail)
    {
        if (min->energy > temp->energy)
            min = temp;
        temp = temp->next;
    }
    if (min->energy > temp->energy)
    {
        min = temp;
    }
    temp = min;
    while (temp != tail)
    {
        temp->print();
        temp = temp->next;
    }
    temp->print();
    temp = head;
    while (temp != min)
    {
        temp->print();
        temp = temp->next;
    }
}

void imp_res::LIGHT(int num)
{
    if(num==0)
        num = 0;
    else if(num>0)
        num = 1;
    else if(num<1)
        num = -1;
    switch (num)
    {
        case 0:
        {
        customer *temp = cusQueue.Queue;
        if (temp == NULL)
            return;
        do
        {
            temp->print();
            temp = temp->next;
        } while (temp != cusQueue.Queue);
        break;
    }
   case 1:
    {
        customer *temp = cusDesk.CusAtX;
        if (cusDesk.CusAtX == NULL)
            return;
        temp->print();
        temp = temp->next;
        while (temp != cusDesk.CusAtX)
        {
            temp->print();
            temp = temp->next;
        }
        break;
    }
    case -1:
    {
        customer *temp = cusDesk.CusAtX;
        if (cusDesk.CusAtX == NULL)
            return;
        temp->print();
        temp = temp->prev;
        while (temp != cusDesk.CusAtX)
        {
            temp->print();
            temp = temp->prev;
        }
        break;
    }
    default:
        break;
}
}