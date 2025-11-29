#include <iostream>
#include <string>
using namespace std;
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
                delete[] (matrix+i); 
            }
            delete[] matrix;         
            matrix = nullptr;
        }
    }
    Dynarray (string t,int n,int nmasfloat=0) : type(t), length(n){
        if (t=="matrix"){
            matrix= new float*[n];
            this->masfloatlength=nmasfloat;
        }else{
            masfloat=new float[n];
        }
    }
    void ChangeValue(int pos,float ch){
        *(masfloat+pos)=ch;
    }
    void ChangeValue(int pos,float* mas){
        *(matrix+pos)=mas;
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
                *(matrix+i)=*(other.GetDatM()+i);
            }
        }else{
            masfloat=new float[length];
            for (int i=0;i<length;i++){
                *(masfloat+i)=*(other.GetDatF()+i);
            }
        }
    }
    float dayAverage(){
        if (matrix!= nullptr){
            float srznach=0;
            for (int i1=0;i1<length;i1++){
                for (int i2=0;i2<masfloatlength;i2++){
                    srznach+=**((matrix+i1)+i2);
                }
            }   
            return srznach/(masfloatlength*length);
        }else if(masfloat!=nullptr){
            float srznach=0;
            for (int i2=0;i2<length;i2++){
                srznach+=*(masfloat+i2);
            }
            return srznach/length;
        }
    }

};

int main(){
    Dynarray masm("matrix",2);
    Dynarray masf1("float",2);
    masf1.ChangeValue(0,2);
    masf1.ChangeValue(1,7);
    cout<<*(masf1.GetDatF()+0)<<" "<<*(masf1.GetDatF()+1)<<endl;
    Dynarray masf2("float",2);
    masf2.ChangeValue(0,10);
    masf2.ChangeValue(1,25);
    cout<<*(masf2.GetDatF()+0)<<" "<<*(masf2.GetDatF()+1)<<endl;
    masm.ChangeValue(0,masf1.GetDatF());
    masm.ChangeValue(1,masf2.GetDatF());
    cout<<*(*(masm.GetDatM()))<<" "<<*(*(masm.GetDatM())+1)<<" "<<*(*(masm.GetDatM()+1))<<" "<<*(*(masm.GetDatM()+1)+1)<<endl;
    //masm.ChangeValue(0,)
}