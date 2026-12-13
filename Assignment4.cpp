#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int RR=74, M=15, N=10, V=7; const double INF=1e18;

void banner(){
    time_t now=time(0); tm *t=localtime(&now);
    cout<<"\n===============================================\n"
        <<"       DATA STRUCTURES AND ALGORITHMS\n"
        <<"                ASSIGNMENT 4\n"
        <<" UNIVERSITY/CITY INFORMATION & NAVIGATION\n"
        <<"Student Name : Khadija Batool\n"
        <<"Roll Number  : F24-1774\n"
        <<"Date         : "<<1900+t->tm_year<<"-"<<setw(2)<<setfill('0')<<t->tm_mon+1
        <<"-"<<setw(2)<<t->tm_mday<<"\n"
        <<"Time         : "<<setw(2)<<t->tm_hour<<":"<<setw(2)<<t->tm_min
        <<":"<<setw(2)<<t->tm_sec<<setfill(' ')<<"\n"
        <<"RR=74, T=7, U=4 | Hash size=15 | Start=4 | Destination=0\n"
        <<"===============================================\n";
}
int hashIndex(const string &s){
    int sum=0; for(int i=0;i<(int)s.size();i++) sum+=(unsigned char)s[i];
    return (sum+RR)%M;
}

// PART 1A: Separate chaining
struct Chain { string key; Chain *next; Chain(string s):key(s),next(NULL){} };
class Chaining {
    Chain *a[M];
public:
    Chaining(){for(int i=0;i<M;i++)a[i]=NULL;}
    void insert(string s){
        int h=hashIndex(s); Chain *p=new Chain(s);
        if(!a[h])a[h]=p; else {Chain*q=a[h];while(q->next)q=q->next;q->next=p;}
        cout<<"Insert \""<<s<<"\" at index "<<h<<"\n";
    }
    bool search(string s){
        int h=hashIndex(s),c=0; Chain*p=a[h];
        while(p){c++;if(p->key==s){cout<<"FOUND "<<s<<" at "<<h<<", chain checks="<<c<<"\n";return true;}p=p->next;}
        cout<<"NOT FOUND "<<s<<", chain checks="<<c<<"\n";return false;
    }
    void erase(string s){
        int h=hashIndex(s);Chain*p=a[h],*prev=NULL;
        while(p){if(p->key==s){if(prev)prev->next=p->next;else a[h]=p->next;delete p;cout<<"Deleted "<<s<<"\n";return;}prev=p;p=p->next;}
        cout<<"Key not found for deletion.\n";
    }
    void display(){
        cout<<"\nCHAINING TABLE\n";
        for(int i=0;i<M;i++){cout<<"["<<i<<"] -> ";Chain*p=a[i];while(p){cout<<"["<<p->key<<"] -> ";p=p->next;}cout<<"NULL\n";}
    }
    ~Chaining(){for(int i=0;i<M;i++){while(a[i]){Chain*p=a[i];a[i]=a[i]->next;delete p;}}}
};
class LinearProbing {
    string a[M]; bool used[M]; int collisions;
public:
    LinearProbing():collisions(0){for(int i=0;i<M;i++)used[i]=false;}
    void insert(string s){
        int home=hashIndex(s),p=home,tries=0;
        while(used[p]&&tries<M){cout<<"Collision for "<<s<<" at "<<p<<"; probe next.\n";collisions++;p=(p+1)%M;tries++;}
        if(tries==M){cout<<"Table full!\n";return;}
        a[p]=s;used[p]=true;cout<<"Inserted "<<s<<" | home="<<home<<" | final="<<p<<"\n";
    }
    void display(){cout<<"\nLINEAR PROBING TABLE\n";for(int i=0;i<M;i++)cout<<"["<<i<<"] "<<(used[i]?a[i]:"<EMPTY>")<<"\n";cout<<"Insertion collisions="<<collisions<<"\n";}
};
void hashing(){
    string k[N]={"Home of Khadija Batool","University of Haripur","DHQ Hospital Haripur",
    "Sabzi Mandi Haripur","Central Library Haripur","Committee Chowk Haripur",
    "Haripur Railway Station","Zafar Park Haripur","Alghazi Hospital Haripur",
    "Daewoo Bus Terminal Haripur"};
    cout<<"\n========== PART 1: HASHING ==========\n"
        <<"m=11+(74 mod 5)=15; h(key)=(ASCII sum including spaces + 74) mod 15\n";
    Chaining c;for(int i=0;i<N;i++)c.insert(k[i]);c.display();
    cout<<"\nChaining search tests:\n";c.search(k[2]);c.search("Haripur Science Museum");
    c.erase(k[3]);c.display();
    cout<<"Load factor before deletion=10/15="<<10.0/15<<"\n";
    cout<<"Load factor after deletion=9/15="<<9.0/15<<"\n";
    cout<<"\nLINEAR PROBING INSERTIONS\n";LinearProbing lp;for(int i=0;i<N;i++)lp.insert(k[i]);lp.display();
    cout<<"Comparison: Chaining stores colliding keys in linked lists. Linear probing searches the next free array slot; this can form clusters.\n";
}

// PART 2: BST
struct BNode{int x;BNode*l,*r;BNode(int v):x(v),l(NULL),r(NULL){}};
class BST{
    BNode*root;
    BNode*ins(BNode*p,int x){if(!p)return new BNode(x);if(x<p->x)p->l=ins(p->l,x);else if(x>p->x)p->r=ins(p->r,x);return p;}
    bool find(BNode*p,int x){if(!p)return false;if(p->x==x)return true;return x<p->x?find(p->l,x):find(p->r,x);}
    void in(BNode*p){if(p){in(p->l);cout<<p->x<<" ";in(p->r);}}
    void pre(BNode*p){if(p){cout<<p->x<<" ";pre(p->l);pre(p->r);}}
    void post(BNode*p){if(p){post(p->l);post(p->r);cout<<p->x<<" ";}}
    int ht(BNode*p){if(!p)return -1;int a=ht(p->l),b=ht(p->r);return 1+(a>b?a:b);}
    BNode*min(BNode*p){while(p&&p->l)p=p->l;return p;}
    BNode*del(BNode*p,int x){
        if(!p)return NULL;
        if(x<p->x)p->l=del(p->l,x);else if(x>p->x)p->r=del(p->r,x);
        else if(!p->l){BNode*q=p->r;delete p;return q;}
        else if(!p->r){BNode*q=p->l;delete p;return q;}
        else{BNode*q=min(p->r);p->x=q->x;p->r=del(p->r,q->x);}return p;
    }
    void sideways(BNode*p,int space){if(!p)return;sideways(p->r,space+5);for(int i=0;i<space;i++)cout<<" ";cout<<p->x<<"\n";sideways(p->l,space+5);}
    void clear(BNode*p){if(p){clear(p->l);clear(p->r);delete p;}}
public:
    BST():root(NULL){} void insert(int x){root=ins(root,x);}bool search(int x){return find(root,x);}
    void inorder(){in(root);cout<<"\n";}void preorder(){pre(root);cout<<"\n";}void postorder(){post(root);cout<<"\n";}
    int height(){return ht(root);}int smallest(){BNode*p=min(root);return p?p->x:-1;}
    int largest(){BNode*p=root;while(p&&p->r)p=p->r;return p?p->x:-1;}
    void erase(int x){root=del(root,x);}void show(){cout<<"BST (right branch above):\n";sideways(root,0);}
    ~BST(){clear(root);}
};
void bstPart(){
    cout<<"\n========== PART 2: BINARY SEARCH TREE ==========\n";
    int a[10];cout<<"Generated keys: ";
    for(int i=0;i<10;i++){a[i]=(RR+13*i)%100;cout<<a[i]<<" ";}
    cout<<"\nInsert in required order:\n";BST t;for(int i=0;i<10;i++){cout<<"Insert "<<a[i]<<"\n";t.insert(a[i]);}
    t.show();cout<<"Inorder: ";t.inorder();cout<<"Preorder: ";t.preorder();cout<<"Postorder: ";t.postorder();
    cout<<"Height in edges="<<t.height()<<"\nSmallest="<<t.smallest()<<"\nLargest="<<t.largest()<<"\n";
    cout<<"Search key_5="<<a[5]<<": "<<(t.search(a[5])?"FOUND":"NOT FOUND")<<"\n";
    cout<<"Delete original root key_0="<<a[0]<<" using inorder successor when it has two children.\n";
    t.erase(a[0]);t.show();cout<<"Updated inorder: ";t.inorder();
}

// PART 3: Graph adjacency list, BFS/DFS
const string loc[V]={"University of Haripur","DHQ Hospital Haripur","Sabzi Mandi Haripur",
"Central Library Haripur","Committee Chowk","Haripur Railway Station","Zafar Park Haripur"};
struct Adj{int v; double w; Adj*next; Adj(int a,double b):v(a),w(b),next(NULL){}};
class Graph{
    Adj*head[V];double mat[V][V];int edges;
    void addList(int u,int v,double w){Adj*p=new Adj(v,w);if(!head[u])head[u]=p;else{Adj*q=head[u];while(q->next)q=q->next;q->next=p;}}
    void dfsVisit(int u,bool seen[]){
        seen[u]=true;cout<<u<<" - "<<loc[u]<<"\n";bool done[V]={false};
        for(int n=0;n<V;n++){int best=-1;for(int j=0;j<V;j++)if(!done[j]&&mat[u][j]>0&&(best==-1||loc[j]<loc[best]))best=j;
            if(best==-1)break;done[best]=true;if(!seen[best])dfsVisit(best,seen);}
    }
public:
    Graph():edges(0){for(int i=0;i<V;i++){head[i]=NULL;for(int j=0;j<V;j++)mat[i][j]=0;}}
    bool add(int u,int v,double w){if(u<0||u>=V||v<0||v>=V||u==v||w<=0||mat[u][v])return false;
        mat[u][v]=mat[v][u]=w;addList(u,v,w);addList(v,u,w);edges++;return true;}
    void locations(){cout<<"\nVERTEX TABLE\n";for(int i=0;i<V;i++)cout<<i<<" : "<<loc[i]<<"\n";}
    void adjacency(){cout<<"\nADJACENCY LIST (distance km)\n";for(int i=0;i<V;i++){cout<<i<<" "<<loc[i]<<" -> ";for(Adj*p=head[i];p;p=p->next)cout<<"("<<p->v<<","<<p->w<<"km) ";cout<<"\n";}}
    bool connected(){bool seen[V]={false};int q[V],f=0,r=0;q[r++]=0;seen[0]=true;while(f<r){int u=q[f++];for(int v=0;v<V;v++)if(mat[u][v]&&!seen[v]){seen[v]=true;q[r++]=v;}}for(int i=0;i<V;i++)if(!seen[i])return false;return true;}
    void bfs(int s){bool seen[V]={false};int q[V],f=0,r=0;q[r++]=s;seen[s]=true;cout<<"\nBFS from "<<s<<" (alphabetical neighbours):\n";
        while(f<r){int u=q[f++];cout<<u<<" - "<<loc[u]<<"\n";bool done[V]={false};for(int n=0;n<V;n++){int best=-1;for(int j=0;j<V;j++)if(!done[j]&&mat[u][j]>0&&(best==-1||loc[j]<loc[best]))best=j;
            if(best==-1)break;done[best]=true;if(!seen[best]){seen[best]=true;q[r++]=best;}}}}
    void dfs(int s){bool seen[V]={false};cout<<"\nDFS from "<<s<<" (alphabetical neighbours):\n";dfsVisit(s,seen);}
    void dijkstra(int s,int dest);
    ~Graph(){for(int i=0;i<V;i++)while(head[i]){Adj*p=head[i];head[i]=p->next;delete p;}}
};

// PART 4: Own min-heap and Dijkstra
struct HItem{double d; int v;};
class MinHeap{
    HItem a[200];int n,shown;
    bool less(HItem x,HItem y){return x.d<y.d||(x.d==y.d&&x.v<y.v);}
    void swapAt(int i,int j){HItem t=a[i];a[i]=a[j];a[j]=t;}
    void state(string op){if(shown>=5)return;shown++;cout<<"Heap after operation "<<shown<<" ("<<op<<"): ";
        if(!n)cout<<"EMPTY";for(int i=0;i<n;i++)cout<<"("<<a[i].v<<","<<a[i].d<<") ";cout<<"\n";}
public:
    MinHeap():n(0),shown(0){}
    bool empty(){return n==0;}
    void insert(int v,double d){if(n>=200)return;a[n]={d,v};int i=n++;while(i>0){int p=(i-1)/2;if(!less(a[i],a[p]))break;swapAt(i,p);i=p;}state("insert v="+to_string(v)+", d="+to_string(d));}
    HItem extract(){HItem x=a[0];a[0]=a[--n];int i=0;while(true){int l=2*i+1,r=l+1,b=i;if(l<n&&less(a[l],a[b]))b=l;if(r<n&&less(a[r],a[b]))b=r;if(b==i)break;swapAt(i,b);i=b;}state("extractMin v="+to_string(x.v)+", d="+to_string(x.d));return x;}
};
void Graph::dijkstra(int s,int dest){
    double d[V]; int prev[V];for(int i=0;i<V;i++){d[i]=INF;prev[i]=-1;}MinHeap h;d[s]=0;h.insert(s,0);
    cout<<"\nDIJKSTRA - own array-based binary min-heap\n";
    while(!h.empty()){HItem x=h.extract();int u=x.v;if(x.d>d[u])continue;
        for(int v=0;v<V;v++)if(mat[u][v]>0&&d[u]+mat[u][v]<d[v]){d[v]=d[u]+mat[u][v];prev[v]=u;h.insert(v,d[v]);}}
    cout<<"\nShortest distances from "<<s<<" ("<<loc[s]<<"):\n";for(int i=0;i<V;i++){cout<<i<<" "<<loc[i]<<" : ";if(d[i]==INF)cout<<"UNREACHABLE\n";else cout<<d[i]<<" km\n";}
    cout<<"\nShortest path to "<<dest<<" ("<<loc[dest]<<"):\n";if(d[dest]==INF){cout<<"No route found.\n";return;}
    int path[V],n=0,u=dest;while(u!=-1&&n<V){path[n++]=u;u=prev[u];}
    for(int i=n-1;i>=0;i--){cout<<path[i]<<" "<<loc[path[i]];if(i)cout<<" -> ";}cout<<"\nTotal distance="<<d[dest]<<" km\n";
}

// PART 5: Kahn topological sorting with array queue
class Topological{
    static const int C=6;string name[C]={"Programming Fundamentals","Object-Oriented Programming","Data Structures","Algorithms","Database Systems","Software Engineering"};
    int e[C][C];
public:
    Topological(){for(int i=0;i<C;i++)for(int j=0;j<C;j++)e[i][j]=0;
        e[0][1]=1;e[0][2]=1;e[1][2]=1;e[2][3]=1;e[2][4]=1;e[3][5]=1;e[4][5]=1;}
    void edges(){cout<<"\nCOURSE DEPENDENCIES\n";for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(e[i][j])cout<<name[i]<<" -> "<<name[j]<<"\n";}
    bool sort(){
        int in[C]={0};for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(e[i][j])in[j]++;
        cout<<"Indegrees: ";for(int i=0;i<C;i++)cout<<"["<<i<<"]="<<in[i]<<" ";cout<<"\n";
        int q[C],f=0,r=0;for(int i=0;i<C;i++)if(in[i]==0)q[r++]=i;int done=0;
        cout<<"Topological order: ";while(f<r){int u=q[f++];cout<<name[u];done++;if(done<C)cout<<" -> ";
            for(int v=0;v<C;v++)if(e[u][v]){in[v]--;if(in[v]==0)q[r++]=v;}}
        cout<<"\nProcessed "<<done<<" of "<<C<<" vertices.\n";if(done<C){cout<<"CYCLE DETECTED: no valid topological order.\n";return false;}
        cout<<"No cycle: valid topological order exists.\n";return true;
    }
    void cycleTest(){cout<<"\nAdd reverse of edge Programming Fundamentals -> OOP.\n";e[1][0]=1;sort();}
};

int main(){
    banner();
    cout<<"PROJECT: HARIPUR UNIVERSITY/CITY INFORMATION AND NAVIGATION SYSTEM\n";
    hashing();
    bstPart();

    cout<<"\n========== PART 3: GRAPH, BFS AND DFS ==========\n";
    Graph g;g.locations();
    cout<<"\nEnter 10 unique DIRECT road connections from Google Maps.\n"
        <<"Use Driving mode for every measurement. Enter: fromVertex toVertex distanceKm (e.g. 1.5)\n"
        <<"Distances must be positive kilometres (decimals are allowed); no self-loop or repeated pair.\n"
        <<"Do not guess: check each route in Google Maps before entering it.\n";
    int count=0;while(count<10){int u,v; double w;cout<<"Road "<<count+1<<": ";
        if(!(cin>>u>>v>>w)){cin.clear();cin.ignore(10000,'\n');cout<<"Enter three integers.\n";continue;}
        if(!g.add(u,v,w)){cout<<"Invalid/duplicate road. Try again.\n";continue;}
        cout<<"Saved: "<<loc[u]<<" <-> "<<loc[v]<<" = "<<w<<" km\n";count++;}
    while(!g.connected()){
        cout<<"The graph is not connected yet. Add another direct Google Maps road connection.\n";
        int u,v; double w; cout<<"Extra road (fromVertex toVertex distanceKm): ";
        if(!(cin>>u>>v>>w)){cin.clear();cin.ignore(10000,'\n');cout<<"Enter three valid values.\n";continue;}
        if(!g.add(u,v,w)){cout<<"Invalid or duplicate road. Try again.\n";continue;}
        cout<<"Saved extra road.\n";
    }
    g.adjacency();cout<<"Road count="<<count<<" or more\n";
    cout<<"Connected graph check: PASS - all seven locations are reachable.\n";
    const int START=RR%7,DEST=(RR+3)%7;
    g.bfs(START);g.dfs(START);

    cout<<"\n========== PART 4: DIJKSTRA ==========\n";
    cout<<"Personalized start="<<START<<", destination="<<DEST<<"\n";g.dijkstra(START,DEST);

    cout<<"\n========== PART 5: TOPOLOGICAL SORT ==========\n";
    Topological topo;topo.edges();cout<<"\nInitial acyclic graph:\n";topo.sort();
    cout<<"\nCycle detection after adding reverse dependency:\n";topo.cycleTest();
    return 0;
}
