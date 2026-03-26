#include<iostream>
using namespace std;

class Patient{
private:
    int patientID;
    string name;
    int age;
    string phone;

public:
    void input(){
        cout<<"Enter Patient ID:";
        cin>>patientID;
        cout<<"Enter Name:";
        cin>>name;
        cout<<"Enter Age:";
        cin>>age;
        cout<<"Enter Phone:";
        cin>>phone;
    }

    int getID(){
        return patientID;
    }

    void display(){
        cout<<"ID:"<<patientID<<" Name:"<<name<<" Age:"<<age<<" Phone:"<<phone<<endl;
    }
    
};

class Visit{
private:
    int patientID;
    string date;
    string diagnosis;
    string prescription;

public:
    void input(){
        cout<<"Enter Patient ID:";
        cin>>patientID;
        cout<<"Enter Date:";
        cin>>date;
        cout<<"Enter Diagnosis:";
        cin>>diagnosis;
        cout<<"Enter Prescription:";
        cin>>prescription;
    }
    
    int getPatientID(){
        return patientID;
    }
    
    string getDate(){
        return date;
    }
    

    void display(){
        cout<<"Date:"<<date<<" Diagnosis:"<<diagnosis<<" Prescription:"<<prescription<<endl;
    }
    
};

class HospitalSystem{
private:
    Patient patients[100];
    Visit visits[200];
    int pCount=0;
    int vCount=0;

public:
    bool patientExists(int id){
        for(int i=0;i<pCount;i++){
            if(patients[i].getID()==id)
                return true;
        }
        return false;
    }
    
    void registerPatient(){
        patients[pCount].input();

        if(patientExists(patients[pCount].getID())){
            cout<<"Patient ID exists"<<endl;
            return;
        }

        pCount++;
        cout<<"Patient added"<<endl;
    }

    void addVisit(){
        Visit v;
        v.input();

        if(!patientExists(v.getPatientID())){
            cout<<"Patient not found"<<endl;
            return;
        }

        visits[vCount]=v;
        vCount++;
        cout<<"Visit added"<<endl;
    }
    
    void searchPatient(){
        int id;
        cout<<"Enter Patient ID:";
        cin>>id;

        bool found=false;

        for(int i=0;i<pCount;i++){
            if(patients[i].getID()==id){
                patients[i].display();

                for(int j=0;j<vCount;j++){
                    if(visits[j].getPatientID()==id){
                        visits[j].display();
                    }
                }

                found=true;
            }
        }

        if(!found)
            cout<<"Not found"<<endl;
    }
    
    void frequentPatients(){
        int N;
        cout<<"Enter minimum visits:";
        cin>>N;

        for(int i=0;i<pCount;i++){
            int count=0;

            for(int j=0;j<vCount;j++){
                if(visits[j].getPatientID()==patients[i].getID()){
                    count++;
                }
            }

            if(count>N){
                patients[i].display();
                cout<<"Visits:"<<count<<endl;
            }
        }
    }

    void monthlyVisits(){
        string month;
        cout<<"Enter month (MM):";
        cin>>month;

        int total=0;

        for(int i=0;i<vCount;i++){
            if(visits[i].getDate().substr(3,2)==month){
                total++;
            }
        }

        cout<<"Total visits:"<<total<<endl;
    }
};

int main(){
    HospitalSystem system;
    int choice;

    do{
        cout<<"\n1.Register Patient\n2.Add Visit\n3.Search Patient\n4.Frequent Patients\n5.Monthly Visits\n6.Exit\n";
        cout<<"Enter choice:";
        cin>>choice;

        switch(choice){
            case 1:system.registerPatient();break;
            case 2:system.addVisit();break;
            case 3:system.searchPatient();break;
            case 4:system.frequentPatients();break;
            case 5:system.monthlyVisits();break;
            case 6:cout<<"Exit"<<endl;break;
            default:cout<<"Invalid"<<endl;
        }

    }while(choice!=6);

    return 0;
}
