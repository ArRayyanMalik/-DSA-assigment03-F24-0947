#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int RR=47, T=4, U=7, N=8+(RR%5);
struct Record { string id, name, detail; int priority; };

void banner(){
    time_t now=time(0); tm *lt=localtime(&now);
    cout<<"========================================================\nDATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 3\n"
        <<"Student Name : Arrayyan Khalid\nRoll Number   : F24-0947\n"
        <<"Date          : "<<put_time(lt,"%Y-%m-%d")<<"\nTime          : "<<put_time(lt,"%H:%M:%S")
        <<"\n========================================================\n";
}
Record makeRecord(int k){
    const string names[10]={"Arrayyan Khalid","Ayesha Khan","Ali Raza","Hira Ahmed","Usman Shah",
      "Fatima Noor","Hamza Malik","Zainab Iqbal","Bilal Hussain","Maham Tariq"};
    const string details[10]={"Prescription refill","Pain relief medicine","Cough syrup order","Vitamin order",
      "Blood pressure medicine","Allergy medicine","Antibiotic prescription","First-aid supplies","Diabetes medicine","Eye drops"};
    Record r; r.id=string("47")+(k<10?"0":"")+to_string(k); r.name=names[k-1]; r.detail=details[k-1];
    r.priority=((k*(U+2)+T)%3)+1; return r;
}
Record original[N];
struct QNode { Record data; QNode* next; QNode(Record r):data(r),next(NULL){} };
class Queue {
    QNode *frontNode,*rearNode; int count;
public:
    Queue():frontNode(NULL),rearNode(NULL),count(0){}
    bool isEmpty(){return frontNode==NULL;}
    void enqueue(Record r){QNode*n=new QNode(r); if(isEmpty())frontNode=rearNode=n;else{rearNode->next=n;rearNode=n;}count++;}
    bool dequeue(Record &r){if(isEmpty())return false;QNode*t=frontNode;r=t->data;frontNode=frontNode->next;if(!frontNode)rearNode=NULL;delete t;count--;return true;}
    bool front(Record &r){if(isEmpty())return false;r=frontNode->data;return true;}
    void display(){QNode*p=frontNode;while(p){cout<<p->data.id<<"("<<p->data.name<<") -> ";p=p->next;}cout<<"NULL\n";}
    int size(){return count;}
    void ends(){if(isEmpty())cout<<"Queue empty\n";else cout<<"Front="<<frontNode->data.id<<", Rear="<<rearNode->data.id<<", Size="<<count<<"\n";}
};
struct PNode{Record data;PNode*next;PNode(Record r):data(r),next(NULL){}};
class PriorityQueue{
 PNode*head;
public: PriorityQueue():head(NULL){}
 void insert(Record r){PNode*n=new PNode(r);if(!head||r.priority<head->data.priority){n->next=head;head=n;return;}
   PNode*p=head;while(p->next&&p->next->data.priority<=r.priority)p=p->next;n->next=p->next;p->next=n;}
 bool remove(Record&r){if(!head)return false;PNode*t=head;r=t->data;head=head->next;delete t;return true;}
 void display(){for(PNode*p=head;p;p=p->next)cout<<p->data.id<<"[P"<<p->data.priority<<"] -> ";cout<<"NULL\n";}
};
struct DNode{Record data;DNode*prev,*next;DNode(Record r):data(r),prev(NULL),next(NULL){}};
class Deque{
 DNode*f,*b;public:Deque():f(NULL),b(NULL){}
 void insertFront(Record r){DNode*n=new DNode(r);if(!f)f=b=n;else{n->next=f;f->prev=n;f=n;}}
 void insertRear(Record r){DNode*n=new DNode(r);if(!b)f=b=n;else{b->next=n;n->prev=b;b=n;}}
 bool deleteFront(Record&r){if(!f)return false;DNode*t=f;r=t->data;f=f->next;if(f)f->prev=NULL;else b=NULL;delete t;return true;}
 bool deleteRear(Record&r){if(!b)return false;DNode*t=b;r=t->data;b=b->prev;if(b)b->next=NULL;else f=NULL;delete t;return true;}
 void display(){for(DNode*p=f;p;p=p->next)cout<<p->data.id<<" <-> ";cout<<"NULL\n";}
};
int linearSearch(Record a[],string id,int &c){c=0;for(int i=0;i<N;i++){c++;if(a[i].id==id)return i;}return -1;}
void bubbleSort(Record a[]){for(int i=0;i<N-1;i++)for(int j=0;j<N-i-1;j++)if(a[j].id>a[j+1].id){Record t=a[j];a[j]=a[j+1];a[j+1]=t;}}
int binarySearch(Record a[],string id,int &c){int low=0,high=N-1;c=0;while(low<=high){int mid=(low+high)/2;c++;cout<<"low="<<low<<" mid="<<mid<<" high="<<high<<" -> "<<a[mid].id<<"\n";if(a[mid].id==id)return mid;if(a[mid].id<id)low=mid+1;else high=mid-1;}return -1;}
int main(){
 banner();
 cout<<"\nPERSONALIZED DATA: RR=47 T=4 U=7 N="<<N<<"\n";
 for(int i=1;i<=N;i++){original[i-1]=makeRecord(i);cout<<original[i-1].id<<" "<<original[i-1].name<<" | "<<original[i-1].detail<<" | P"<<original[i-1].priority<<"\n";}
 cout<<"\nPART 1: QUEUE USING LINKED LIST\n";
 Queue q;for(int i=0;i<N;i++)q.enqueue(original[i]);q.display();
 for(int i=0;i<3;i++){Record r;if(q.dequeue(r))cout<<"Dequeued "<<r.id<<"\n";q.ends();}
 cout<<"Queue remaining: ";q.display();
 cout<<"\nPART 2: PRIORITY QUEUE (stable for equal priority)\n";
 PriorityQueue pq;for(int i=0;i<N;i++){pq.insert(original[i]);cout<<"After inserting "<<original[i].id<<": ";pq.display();}
 Record served;cout<<"Serving order:\n";while(pq.remove(served))cout<<served.id<<" P"<<served.priority<<"\n";
 cout<<"\nPART 3: DEQUE\n";Deque dq;for(int i=0;i<N;i++){dq.insertRear(original[i]);cout<<"Insert rear "<<original[i].id<<": ";dq.display();}
 Record vip;vip.id="4799";vip.name="VIP Customer";vip.detail="Urgent prescription";vip.priority=1;
 dq.insertFront(vip);cout<<"Insert VIP at front: ";dq.display();
 dq.deleteRear(served);cout<<"Delete rear (latest original "<<served.id<<"): ";dq.display();
 dq.deleteFront(served);cout<<"Delete front ("<<served.id<<"): ";dq.display();
 dq.insertRear(vip);cout<<"Insert VIP at rear: ";dq.display();
 dq.deleteRear(served);cout<<"Delete rear ("<<served.id<<"): ";dq.display();
 cout<<"\nPART 4: SEARCHING\n";int c;string existing="4708",missing="4700";
 int x=linearSearch(original,existing,c);cout<<"Linear "<<existing<<": "<<(x>=0?"FOUND":"NOT FOUND")<<", comparisons="<<c<<"\n";
 x=linearSearch(original,missing,c);cout<<"Linear "<<missing<<": "<<(x>=0?"FOUND":"NOT FOUND")<<", comparisons="<<c<<"\n";
 Record sorted[N];for(int i=0;i<N;i++)sorted[i]=original[i];bubbleSort(sorted);
 cout<<"Sorted IDs: ";for(int i=0;i<N;i++)cout<<sorted[i].id<<" ";cout<<"\n";
 x=binarySearch(sorted,existing,c);cout<<"Binary "<<existing<<": "<<(x>=0?"FOUND":"NOT FOUND")<<", comparisons="<<c<<"\n";
 x=binarySearch(sorted,missing,c);cout<<"Binary "<<missing<<": "<<(x>=0?"FOUND":"NOT FOUND")<<", comparisons="<<c<<"\n";
 cout<<"\nEmpty queue demonstration:\n";Queue empty;Record temp;if(!empty.dequeue(temp))cout<<"Cannot dequeue: queue is empty.\n";
 cout<<"\nEND OF ASSIGNMENT 3\n";return 0;
}
