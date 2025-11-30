ФИО: Ефимюк Юрий Дмитриевич

Группа: СКБ 251

**1. Задание**
Вы анализируете данные с температурных датчиков в разных городах.
Каждый ряд — один день (до 30 дней), каждый столбец — измерения за день (до 24 часов).
Программа должна:
1. Запросить количество дней d и измерений в дне h;
2. Создать двумерный динамический массив float** data;
3. Считать значения (температуру) с клавиатуры;
4. Реализовать функции:
    * float dayAverage(float* row, int h);
    * float overallAverage(float** p, int d, int h);
    * void showHotDays(float** p, int d, int h); — выводит дни, где средняя температура
">" общей средней;
5. Освободить память.

**2. Описание алгоритма**
Программа Протестирова на UNIX системах(mac os)
Функции

1. **~Dynarray** - деструктор структуры

2. **operator=** - оператор присваивания
   * Выполняет глубокое копирование данных между объектами
   * Освобождает старую память перед копированием новых данных

3. **Dynarray(string t, int n, int nmasfloat)** - создание объекта
   * `t` - тип данных: "matrix" (матрица) или "float" (массив)
   * `n` - основной размер (количество дней для матрицы, элементов для массива)
   * `nmasfloat` - размер внутренних массивов матрицы 
4. **ChangeValue(int pos, float ch)** - изменение значения в одномерном массиве
   * `pos` - позиция элемента в массиве 
   * `ch` - новое значение температуры

5. **ChangeValue(int pos, float"*" mas, int l)** - копирование данных в матрицу
   * `pos` - номер дня 
   * `mas` - указатель на массив с данными дня
   * `l` - количество измерений для копирования
6. **GetDatF()** - получение указателя на одномерный массив
   * Возвращает `float*` - указатель на массив температурных измерений

7. **GetDatM()** - получение указателя на матрицу
   * Возвращает `float**` - указатель на массив указателей (матрицу дней)
   * Используется для доступа ко всем данным измерений

8. **GetValueF(int pos)** - доступ к элементу одномерного массива
   * `pos` - позиция элемента

9. **GetValueM(int pos)** - доступ к строке матрицы
   * `pos` - номер дня (строка матрицы)
10. **dayAverage(int l, int key)** - вычисление средних значений
    * `l` - количество измерений в дне
    * `key` - режим работы:
      - `key = 0`: вычисляет общее среднее по всем дням
      - `key > 0`: вычисляет среднее для конкретного дня 

11. **Конструктор копирования Dynarray(Dynarray& other)** - создание копии объекта
    * Выполняет копирование данных в глубину

**3. Код**
```cpp
#include <iostream>
#include <string>
using namespace std;
#define O1
struct Dynarray {
    private:

        float **matrix=nullptr;
        float *masfloat=nullptr;
        int masfloatlength=0;
    public:
        string type;
        int length;
    ~Dynarray(){
        if (masfloat!=nullptr){
            delete[] masfloat;
            masfloat=nullptr;
        }else 
        if (matrix != nullptr) {
            for (int i = 0; i < length; i++) {
                delete[] *(matrix+i); 
            }
            delete[] matrix;         
            matrix = nullptr;
        }
    }
    Dynarray& operator=(const Dynarray& other) {
        if (this != &other) {
            if (masfloat != nullptr) {
                delete[] masfloat;
                masfloat = nullptr;
            }
            if (matrix != nullptr) {
                for (int i = 0; i < length; i++) {
                    delete[] *(matrix + i);
                }
                delete[] matrix;
                matrix = nullptr;
            }

            type = other.type;
            length = other.length;
            masfloatlength = other.masfloatlength;

            if (type == "matrix") {
                matrix = new float*[length];
                for (int i = 0; i < length; i++) {
                    *(matrix + i) = new float[masfloatlength];
                    for (int j = 0; j < masfloatlength; j++) {
                        *(*(matrix + i) + j) = *(*(other.matrix + i) + j);
                    }
                }
            } else {
                masfloat = new float[length];
                for (int i = 0; i < length; i++) {
                    *(masfloat + i) = *(other.masfloat + i);
                }
            }
        }
        return *this;
    }
    Dynarray (string t,int n,int nmasfloat=0) : type(t), length(n){
        if (t=="matrix"){
            matrix= new float*[n];
            this->masfloatlength=nmasfloat;
            for (int x=0;x<n;x++){
                *(matrix+x)=new float[nmasfloat];
            }
        }else{
            masfloat=new float[n];
        }
    }
    void ChangeValue(int pos,float ch){
        *(masfloat+pos)=ch;
    }
    void ChangeValue(int pos, float* mas,int l=0) {
        if (matrix != nullptr && pos >= 0 && pos < length && mas != nullptr) {
            for (int i = 0; i < l; i++) {
                *(*(matrix + pos) + i) = *(mas + i);  
            }
        }
    }
    float* GetValueF(int pos){
        return (masfloat+pos);
    }
    float** GetValueM(int pos){
        return (matrix+pos);
    }
    float* GetDatF(){
        return masfloat;
    }
    float** GetDatM(){
        return matrix;
    }
    Dynarray (Dynarray& other) : type(other.type), length(other.length){
        if (type=="matrix"){  
            matrix= new float*[length];
            for (int i=0;i<length;i++){
                *(matrix+i)=new float[length];
                for (int x=0;x<length;x++){
                    *(*(matrix+i)+x)=*(*(other.GetDatM()+i)+x);
                }
            }
        }else{
            masfloat=new float[length];
            for (int i=0;i<length;i++){
                *(masfloat+i)=*(other.GetDatF()+i);
            }
        }
    }
    float dayAverage(int l,int key=0){
        if (matrix!= nullptr && key==0){
            float srznach=0;
            for (int i1=0;i1<length;i1++){
                for (int i2=0;i2<l;i2++){
                    srznach+=*(*(matrix+i1)+i2);
                }
            }   
            return srznach/(l*length);
        }else if(key!=0){
            float srznach=0;
            for (int i2=0;i2<l;i2++){
                srznach+=*(*(matrix+key)+i2);
            }
            return srznach/l;
        }
        return 0;
    }

};

int main(){
    int kd;
    int kizm;

#ifdef O
    kd=3;
    kizm=4;
    Dynarray mas("matrix",kd);
    Dynarray b("float",kizm);
    b.ChangeValue(0,10);
    b.ChangeValue(1,12);
    b.ChangeValue(2,14);
    b.ChangeValue(3,11);
    mas.ChangeValue(0,b.GetDatF(),b.length);
    
    b=Dynarray("float",kizm);
    b.ChangeValue(0,5);
    b.ChangeValue(1,4);
    b.ChangeValue(2,7);
    b.ChangeValue(3,8);
    mas.ChangeValue(1,b.GetDatF(),b.length);
    b=Dynarray("float",kizm);
    b.ChangeValue(0,20);
    b.ChangeValue(1,22);
    b.ChangeValue(2,25);
    b.ChangeValue(3,21);
    mas.ChangeValue(2,b.GetDatF(),b.length);
    for (int x=0;x<kd;x++){
        for (int y=0;y<kizm;y++){
            cout<<*(*(mas.GetDatM()+x)+y)<<" ";
        }
        cout<<endl;
    }
    float obsr=mas.dayAverage(kizm);
    cout<<obsr<<endl;
    cout<<"Теплые дни:"<<endl;
    for (int z=0;z<kd;z++){
        if (mas.dayAverage(kizm,z)>obsr){
            cout<<"День: "<<z+1<<" (среднее = "<<mas.dayAverage(kizm,z)<<")"<<endl;
        }
    }
#endif    
#ifndef O
    cout<<"Введите количество дней: ";
    cin>>kd;
    cout<<endl;
    cout<<"Введите количество измерений в дне: ";
    cin>>kizm;
    cout<<endl;
    Dynarray mas("matrix",kd);
    Dynarray b("float",kizm);
    for (int i=0;i<kd;i++){
        cout<<"День "<<i+1<<": ";
        
        for (int x=0;x<kizm;x++){
            float ch;
            cin>>ch;
            b.ChangeValue(x,ch);
        }
        mas.ChangeValue(i,b.GetDatF(),kizm);
    }
    
    for (int x=0;x<kd;x++){
        for (int y=0;y<kizm;y++){
            cout<<*(*(mas.GetDatM()+x)+y)<<" ";
        }
        cout<<endl;
    }
    float obsr=mas.dayAverage(kizm);
    cout<<"Общая средняя температура: "<<obsr<<endl;
    cout<<"Теплые дни:"<<endl;
    for (int z=0;z<kd;z++){
        if (mas.dayAverage(kizm,z)>obsr){
            cout<<"День: "<<z+1<<" (среднее = "<<mas.dayAverage(kizm,z)<<")"<<endl;
        }
    }
#endif
}```
