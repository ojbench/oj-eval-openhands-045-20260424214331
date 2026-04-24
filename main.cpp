#include <cstdio>
#include <iostream>

/* Elevator System Implementation
 * Only cstdio and iostream headers are used as required.
 */

struct MinHeap {
    int *a; int n; int cap;
    MinHeap(int cap_){ cap=cap_; a=new int[cap+5]; n=0; }
    ~MinHeap(){ delete[] a; }
    inline bool empty() const { return n==0; }
    inline int top() const { return a[1]; }
    inline void push(int x){
        if(n+1>cap) return; // safety
        a[++n]=x; int i=n;
        while(i>1){ int p=i>>1; if(a[p] <= a[i]) break; int t=a[p]; a[p]=a[i]; a[i]=t; i=p; }
    }
    inline void pop(){
        if(n==0) return; a[1]=a[n--]; int i=1;
        while(true){ int l=i<<1, r=l+1, s=i; if(l<=n && a[l] < a[s]) s=l; if(r<=n && a[r] < a[s]) s=r; if(s==i) break; int t=a[i]; a[i]=a[s]; a[s]=t; i=s; }
    }
};

struct MaxHeap {
    int *a; int n; int cap;
    MaxHeap(int cap_){ cap=cap_; a=new int[cap+5]; n=0; }
    ~MaxHeap(){ delete[] a; }
    inline bool empty() const { return n==0; }
    inline int top() const { return a[1]; }
    inline void push(int x){
        if(n+1>cap) return; // safety
        a[++n]=x; int i=n;
        while(i>1){ int p=i>>1; if(a[p] >= a[i]) break; int t=a[p]; a[p]=a[i]; a[i]=t; i=p; }
    }
    inline void pop(){
        if(n==0) return; a[1]=a[n--]; int i=1;
        while(true){ int l=i<<1, r=l+1, s=i; if(l<=n && a[l] > a[s]) s=l; if(r<=n && a[r] > a[s]) s=r; if(s==i) break; int t=a[i]; a[i]=a[s]; a[s]=t; i=s; }
    }
};

struct HashSet {
    static const int LG = 21; // size = 2^21 = 2097152
    static const int SZ = 1<<LG;
    int *keys; unsigned char *state; // 0 empty, 1 filled, 2 deleted
    int cnt;
    HashSet(){ keys = new int[SZ]; state = new unsigned char[SZ]; for(int i=0;i<SZ;++i) state[i]=0; cnt=0; }
    ~HashSet(){ delete[] keys; delete[] state; }
    inline unsigned int hash(int x) const {
        unsigned long long v = (unsigned long long)(unsigned int)x;
        v ^= v << 13; v ^= v >> 7; v ^= v << 17; // xorshift
        return (unsigned int)v & (SZ-1);
    }
    bool insert(int x){
        unsigned int h = hash(x); int first_del = -1;
        for(int i=0;;++i){ unsigned int idx = (h + i) & (SZ-1);
            unsigned char st = state[idx];
            if(st==0){ if(first_del!=-1) idx = (unsigned int)first_del; keys[idx]=x; state[idx]=1; ++cnt; return true; }
            if(st==1){ if(keys[idx]==x) return false; }
            else { if(first_del==-1) first_del = (int)idx; }
        }
    }
    bool contains(int x) const {
        unsigned int h = hash(x);
        for(int i=0;;++i){ unsigned int idx = (h + i) & (SZ-1);
            unsigned char st = state[idx];
            if(st==0) return false; if(st==1 && keys[idx]==x) return true;
        }
    }
    bool erase(int x){
        unsigned int h = hash(x);
        for(int i=0;;++i){ unsigned int idx = (h + i) & (SZ-1);
            unsigned char st = state[idx];
            if(st==0) return false; if(st==1 && keys[idx]==x){ state[idx]=2; --cnt; return true; }
        }
    }
    inline int size() const { return cnt; }
};

static inline bool streq(const char* a, const char* b){
    for(; *a && *b; ++a, ++b){ if(*a!=*b) return false; }
    return *a==0 && *b==0;
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n; if(!(std::cin>>n)) return 0;

    const int HEAP_CAP = 600000 + 10;
    MinHeap up(HEAP_CAP); // floors > pos, min-heap
    MaxHeap down(HEAP_CAP); // floors < pos, max-heap
    HashSet valid; // pending requests
    long long pending = 0;
    int pos = 0; int dir = 1; // 1 up, -1 down

    auto clean_up_top = [&](){
        while(!up.empty()){
            int t = up.top();
            if(!valid.contains(t)) { up.pop(); continue; }
            if(t <= pos){ up.pop(); down.push(t); continue; }
            break;
        }
    };
    auto clean_down_top = [&](){
        while(!down.empty()){
            int t = down.top();
            if(!valid.contains(t)) { down.pop(); continue; }
            if(t >= pos){ down.pop(); up.push(t); continue; }
            break;
        }
    };

    char cmd[16];
    for(int i=0;i<n;++i){
        std::cin >> cmd;
        if(streq(cmd, "add")){
            int x; std::cin >> x;
            if(valid.insert(x)){
                ++pending;
                if(x > pos) up.push(x);
                else if(x < pos) down.push(x);
                // if x==pos, ignore (guaranteed not to happen)
            }
        } else if(streq(cmd, "cancel")){
            int x; std::cin >> x;
            if(valid.erase(x)){
                --pending;
            }
        } else if(streq(cmd, "action")){
            if(pending==0) {
                // do nothing; direction unchanged
            } else {
                clean_up_top();
                clean_down_top();
                if(dir==1){
                    if(!up.empty()){
                        int t = up.top(); up.pop();
                        // t must be valid and > pos due to cleaning, but double-check
                        if(valid.contains(t) && t>pos){ pos = t; valid.erase(t); --pending; }
                    } else {
                        dir = -1;
                        clean_up_top();
                        clean_down_top();
                        if(!down.empty()){
                            int t = down.top(); down.pop();
                            if(valid.contains(t) && t<pos){ pos = t; valid.erase(t); --pending; }
                        }
                    }
                } else { // dir == -1
                    if(!down.empty()){
                        int t = down.top(); down.pop();
                        if(valid.contains(t) && t<pos){ pos = t; valid.erase(t); --pending; }
                    } else {
                        dir = 1;
                        clean_up_top();
                        clean_down_top();
                        if(!up.empty()){
                            int t = up.top(); up.pop();
                            if(valid.contains(t) && t>pos){ pos = t; valid.erase(t); --pending; }
                        }
                    }
                }
            }
        } else if(streq(cmd, "locate")){
            std::cout << pos << '\n';
        } else {
            // unknown command; ignore
        }
    }
    return 0;
}
