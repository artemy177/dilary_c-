#include <iostream>
#include <fstream>
#include <string>
using namespace std;


 

struct Node{
    string data;
    int ID;
    Node* next;
    bool status;
    Node(string value,int IDs){
        data = value;
        status = 0;
        ID = IDs;
        next = nullptr;
    }
};
class List{
private:
Node* head;
Node* tail;
public:
void loadFromFile(){
  ifstream file("task.txt");
  if(!file.is_open())return;
  
  string line;
  while (getline(file,line))
  {
    size_t pos = line.find('|');
    if(pos!=string::npos){
      int id = stoi(line.substr(0,pos));
      string data = line.substr(pos+1);
      Node* new_node = new Node(data,id);
      if(!head){
        head = tail = new_node;
      } 
      else{
        tail->next = new_node;
        tail = new_node;
      }
    }
  }
  file.close();
}
List(){
head = nullptr;
tail = nullptr;

loadFromFile();
}
void push_back(const string&value,const int& IDs){
  fstream file("task.txt",ios::app);
    Node* new_node = new Node(value,IDs);
    if(!head){
        head = tail = new_node;
    }
    else{
        tail->next = new_node;
        tail = new_node;
    }
    
    if(file.is_open()){
      file<<IDs<<"|"<<value<<'\n';
      file.close();
    }
    else{
      cout<<"не удалось записать в файл"<<'\n';
    }
}
void print_list(){
  fstream file("task.txt");
  /*Node *current = head;
  if(!head){
    cout<<"Нет заметок"<<'\n';
  }
  while (current){
    cout<<"ID: "<< current->ID<<'\n';
    cout<<"text:"<<current->data<<'\n';
    current = current->next;
  }*/
  if(file.is_open()){
    string line;
    while (getline(file,line))
    {
      cout<<line<<'\n';
    }
    file.close();
  }
  
     
}
void add_node(){
string a;
cout<<"введите текст задачи: "<<'\n';
cin>>a;
int b;
cout<<"введите id задачи: "<<'\n';
cin>>b;
push_back(a,b);
}

void print_ID(int IDs){
  Node* current = head;
  while(current != nullptr &&current->ID != IDs){
    current = current->next;
  }
  if(current !=nullptr){
    //временное решение
    cout<<"ID: "<< current->ID<<'\n';
    cout<<"text:"<<current->data<<'\n';
  }
  else{
    cout<<"нет записки с таким айди"<<'\n';
  }
}

void select_id(){
  int id;
  cout<<"введите ID"<<'\n';
  cin>>id;
  print_ID(id);
}
//удаление по ID
/*void delete_id(const int ID){
  ifstream file("task.txt");
  if(!file.is_open())return;
  
  string line;
  while (getline(file,line))
  {
    size_t pos = line.find('|');
    if(pos!=string::npos){
    int id = stoi(line.substr(0,pos));
    if(ID == id){

    }
}
}
}*/

void clear(){
  ofstream file("task.txt", ios::trunc);
    file.close();
  Node* current = head;
    while (current) {
        Node* next = current->next;  
        delete current;              
        current = next;              
    }
  head = nullptr;
  tail = nullptr;
  cout<<"список очищен!!!"<<'\n';
}

};
void menu(List &test){
  while(true){
  for(int i = 0;i<50;i++){
    cout<<'\n';
  }
int select;
cout<<"=============Ежедневник============="<<'\n';
cout<<"||выберете действие из доступных: ||"<<'\n';
cout<<"||1.добавить заметку              ||"<<'\n';
cout<<"||2.вывести все заметки           ||"<<'\n';
cout<<"||3.вывести заметку по ID         ||"<<'\n';
cout<<"||4.очистить список задач         ||"<<'\n';
cout<<"||5.ВЫХОД                         ||"<<'\n';
cout<<"<<";
cin>>select;

switch (select)
    {
      case 1:
      test.add_node();
      
      break;
      case 2:
      test.print_list();
      
      break;
      case 3:
      test.select_id();
      break;
      case 4:
      test.clear();
      break;
      case 5:
      cout<<"До свидания"<<'\n';
      return;
    }
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
    }
  }
int main(){
setlocale(LC_ALL,"RU");
List test;
menu(test);
}