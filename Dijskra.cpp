//#include <bits/stdc++.h> 
#include <ctime>
#include <fstream>
#include <vector>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <queue>
#include <random>
#include <iterator>
#include <unordered_map>
using namespace std;

/* ---------- Edge ----------------------------------------------- */
struct edge{
    int point_no;
    float len;
    edge(int n,float l):point_no(n),len(l){};
    friend ostream& operator<<(ostream& os, const edge &ed);
    friend bool operator>(const edge a,const edge b);
};

ostream& operator<<(ostream& os, const edge &ed){
    os<<"id -"<<ed.point_no<<" length - "<<ed.len<<'\n';
    return os;
}

bool operator>(const edge a,const edge b){ //operator greater
    return a.len > b.len;
}

/* ---------- Point ---------------------------------------------- */
class point{
private:
    int id;
public:
    vector<edge> edges;      // public for convenience
    int longitude, latitude;

    point(){id = 0;}
    point(int _id): id(_id){}
    int get_id() const { return id; }

    const vector<edge>& get_edges() const { return edges; }
    friend ostream& operator<<(ostream& os, const point pt);
};

ostream& operator<<(ostream& os, const point pt){
    os<<pt.id<<" lat-"<<pt.latitude<<" lon-"<<pt.longitude<<"\n";
    return os;
}

/* ---------- Distance ------------------------------------------- */
float dist(const point &c1,const point &c2){
    return sqrt(pow(c1.longitude - c2.longitude, 2) +
                pow(c1.latitude   - c2.latitude,   2));
}

/* ---------- Graph ----------------------------------------------- */
class Graph{
public:
    vector<point> points;

    void create(int n_points){
        for (int i = 0; i < n_points; ++i){
            point temp(i+1);
            mt19937 g{random_device{}()};
            uniform_int_distribution<> distr(0, 4999);

            temp.latitude  = distr(g);
            temp.longitude = distr(g);

            // simple duplicate‑check 
            for(const auto& p: points){
                if(p.latitude==temp.latitude && p.longitude==temp.longitude){
                    temp.latitude  = distr(g);
                    temp.longitude = distr(g);
                    //cout<<"replaced a double\n"; // testing
                }
            }

            // add edges to all existing points within distance <=180
            for (auto& p: points){
                float _dist = dist(p,temp);
                if (_dist <= 180){
                    p.edges.push_back(edge(temp.get_id(),_dist));
                    temp.edges.push_back(edge(p.get_id(),_dist));
                }
            }

            points.push_back(temp);
        }
    }


    unordered_map<int,int> build_id_to_index() const {
        unordered_map<int,int> mp;
        for (size_t i = 0; i < points.size(); ++i)
            mp[points[i].get_id()] = static_cast<int>(i);
        return mp;
    }

    void display(){
        for(const auto& p: points) cout<<p;
    }

    point rand_point() const{
        mt19937 g{random_device{}()};
        uniform_int_distribution<> distr(0, static_cast<int>(points.size())-1);
        point rpoint = points[distr(g)];
        //cout<<"\n\nid ="<<rpoint.get_id()<<'\n';
        //for(const auto& e : rpoint.edges) cout<<e; //testing
        return rpoint;
    }

    int size() const{ return static_cast<int>(points.size()); }
};

/* ---------- NodeDist -------------------------------------------- */
struct NodeDist {
    float dist;   // distance from source
    int id;       // vertex id

    bool operator>(const NodeDist & other) const{
        return dist > other.dist;
    }
};

/* ---------- Heap---- --------------------------------------------- */
class MinHeap {
public:
    struct DistPoint {float dist; int id;}; 

    vector<DistPoint> heap;
    vector<int> id_map;

    MinHeap(int max_vertices) : heap(1), id_map(max_vertices + 1, -1) {} // dummy on 0, we keep that as baseline for our heap. makes slight difference, but seems to be a standard practice

    inline int parent(int index) { return index / 2; }

    inline int leftChild(int index) { return (2 * index); }

    inline int rightChild(int index) { return (2 * index + 1); }

    void insert(const DistPoint& key)
    {
        heap.push_back(key);
        int index = static_cast<int>(heap.size())-1; //casts to avoid unsigned and signed intagers warnings
        id_map[key.id] = index;
        heapifyUp(index);
    }

    const DistPoint& top() const{ //top gives top address without removing it
        return heap[1];
    }

    void pop(){
        int last_indx = static_cast<int>(heap.size())-1;
        if(last_indx==0) return; //if empty

        swap(heap[1],heap[last_indx]);

        id_map[heap[1].id] = 1; 
        id_map[heap[last_indx].id] = -1;

        heap.pop_back();
        heapifydown(1);

    }

    bool empty() const { return heap.size()==1; }

    void decreaseKey(int v_id, float new_dist){
        int indx = id_map[v_id];
        if(indx == -1)return;            // not in heap yet

        heap[indx].dist = new_dist;
        heapifyUp(indx);                            // re‑order the heap
    }

    void printHeap() const
    {
        cout << "\nids"<<endl;
        for (const DistPoint& elem : heap)
            cout << elem.id << " ";
        cout << "\ndist"<<endl;
        for (const DistPoint& elem : heap)
            cout << elem.dist << " ";
        cout << "\n id map map"<<endl;
        for (int i{};i< 3000;++i)
            cout<<i<<"=" <<id_map[i] << " ";

    }
private:
    void heapifyUp(int indx){
        while (indx>1) {
            if(heap[parent(indx)].dist <= heap[indx].dist) break;
            swap(heap[parent(indx)], heap[indx]);

            id_map[heap[parent(indx)].id] = parent(indx);
            id_map[heap[indx].id] = indx;

            indx = parent(indx);
        }
    }

    void heapifydown(int indx){
        int n = static_cast<int>(heap.size())-1;
        while(true){
            int left = leftChild(indx), right = rightChild(indx);
            int smol = indx;

            if(left<=n && heap[left].dist < heap[smol].dist)
                smol = left;
            if(right<=n && heap[right].dist < heap[smol].dist)
                smol = right;

            if(smol==indx) break;
            swap(heap[smol],heap[indx]);
            id_map[heap[smol].id] = smol;
            id_map[heap[indx].id] = indx;

            indx = smol;
        }

    }



};


/* ---------- Dijkstra ------------------------------------------------------------------------------------------------------------------------------------- */
class Dijkstra {
public:
    static pair<int,float> run(const Graph& g, int src_id){
        static int step_counter=0;
        if (g.size() == 0) return {src_id, 0.0f};

        const int n = g.size();
        vector<float> dist(n+1, numeric_limits<float>::infinity());
        vector<bool>   visited(n+1,false);

        auto id_to_idx = g.build_id_to_index();

        priority_queue<NodeDist,
                       vector<NodeDist>,
                       greater<NodeDist>> pq; //operator overloaded at line 27 making this work same as A* if wee give it a src point as the one to prioritize

        int src_idx = id_to_idx.at(src_id);
        dist[src_idx] = 0.0f;
        pq.push({0.0f, src_id});

        while (!pq.empty()){
            NodeDist cur = pq.top(); pq.pop();
            
            int u   = cur.id;
            int ui  = id_to_idx[u];
            if (visited[ui]) continue;
            
            visited[ui] = true;

            // relax all outgoing edges of u
            for(const auto& e : g.points[ui].edges){
                int v  = e.point_no;
                int vi = id_to_idx[v];
                float ndist = dist[ui] + e.len;

                if (!visited[vi] && ndist < dist[vi]){
                    dist[vi] = ndist;
                    pq.push({ndist, v});
                }
            }
        }

        // find the farthest reachable vertex
        int  farthest_id   = src_id;
        float farthest_dist = -1.0f;

        for (int i=0;i<n;++i){
            if (!visited[i]) continue;          // unreachable
            if (dist[i] > farthest_dist){
                farthest_dist = dist[i];
                farthest_id   = g.points[i].get_id();
            }
        }

        return {farthest_id, farthest_dist};
    }
    
};

/* ---------- UnHeapyDijkstra ------------------------------------------------------------------------------------------------------ */

class UnHeapyDijkstra {
public:
    static std::pair<int,float> run(const Graph& g, int src_id) {
        if (g.size() == 0) return {src_id, 0.0f};

        const int n = g.size();
        std::vector<float> dist(n+1, std::numeric_limits<float>::infinity());
        std::vector<bool>  visited(n+1,false);

        auto id_to_idx = g.build_id_to_index();
        int src_idx = id_to_idx.at(src_id);
        dist[src_idx] = 0.0f;

        for (int k = 0; k < n; ++k) {

            int min_i    = -1;
            float min_dist = std::numeric_limits<float>::infinity();

            for (int i = 0; i < n; ++i) {
                if (!visited[i] && dist[i] < min_dist) {
                    min_dist = dist[i];
                    min_i    = i;
                }
            }

            if (min_i == -1) break;          // no reachable vertex left

            visited[min_i] = true;


            for (const edge& e : g.points[min_i].edges) {
                int v   = e.point_no;
                int vi  = id_to_idx[v];
                float ndist = dist[min_i] + e.len;

                if (!visited[vi] && ndist < dist[vi]) {
                    dist[vi] = ndist;        // relax
                }
            }
        }

        // find the farthest reachable vertex 
        int  farthest_id   = src_id;
        float farthest_dist = -1.0f;

        for (int i = 0; i < n; ++i) {
            if (!visited[i]) continue;          // unreachable
            if (dist[i] > farthest_dist) {
                farthest_dist = dist[i];
                farthest_id   = g.points[i].get_id();
            }
        }

        return {farthest_id, farthest_dist};
    }
};
/* ---------- HeapDijkstra ------------------------------------------------------------------------------------------------------ */

class HeapDijkstra {
public:
    static pair<int,float> run(const Graph& g, int src_id){
        if (g.size() == 0) return {src_id, 0.0f};

        const int n = g.size();
        vector<float> dist(n+1, numeric_limits<float>::infinity());
        vector<bool>   visited(n+1,false);

        auto id_to_idx = g.build_id_to_index();

        MinHeap pq(n);                       // <-- custom heap

        int src_idx = id_to_idx.at(src_id);
        dist[src_idx] = 0.0f;
        pq.insert({0.0f, src_id});

        while (!pq.empty()){
            auto cur = pq.top(); pq.pop();
            int u   = cur.id;
            int ui  = id_to_idx[u];
            if (visited[ui]) continue;

            visited[ui] = true;
            //if(cur.id == 3) pq.printHeap(); //testing heap

            // relax all outgoing edges of u 
            for(const auto& e : g.points[ui].edges){
                int v  = e.point_no;
                int vi = id_to_idx[v];
                float ndist = dist[ui] + e.len;

                if (!visited[vi] && ndist < dist[vi]){
                    dist[vi] = ndist;
                    int v_id = g.points[vi].get_id();   // vertex id
                    auto it = pq.id_map[v_id];  
                    if (it == -1 || pq.heap[it].id != v) {
                        pq.insert({ndist, v});
                    }
                    else
                        pq.decreaseKey(v, ndist);  //decreasing the priority in our heap
                }
            }
        }

        // find the farthest reachable vertex
        int  farthest_id   = src_id;
        float farthest_dist = -1.0f;

        for (int i=0;i<n;++i){
            if (!visited[i]) continue;          // unreachable
            if (dist[i] > farthest_dist){
                farthest_dist = dist[i];
                farthest_id   = g.points[i].get_id();
            }
        }
        return {farthest_id, farthest_dist};
    }
};

pair<double,double> time_test(double& test){
    Graph g;
    const int N = 3000;  
    g.create(N);
    clock_t start{},stop{};
    double result_dijskra_pq{},result_dijskra_heap{};

    point p = g.rand_point();
    int src_id = p.get_id();
    start = clock();
    auto result = Dijkstra::run(g, src_id);
    stop =clock();
    result_dijskra_pq = double(stop-start)/double(CLOCKS_PER_SEC);  //time of Dijkstra in sec
    start = clock();
    auto result2 = HeapDijkstra::run(g, src_id);
    stop =clock();
    result_dijskra_heap= double(stop-start)/double(CLOCKS_PER_SEC); //time of HeapDijkstra in sec
    start=clock();
    auto result3 = UnHeapyDijkstra::run(g, src_id);
    stop =clock();
    test = double(stop-start)/double(CLOCKS_PER_SEC);
    if(result != result2 || result!=result3)
    {
        cout<<"result Djiskra  "<<result3.first<<" result PQ Djiskra "<<result.first<<" result Djiskra "<<result2.first<<endl;        
    }


    return {result_dijskra_pq,result_dijskra_heap};
}

float test_path(){
    Graph g;
    const int N = 3000;  
    g.create(N);

    point p = g.rand_point();
    int src_id = p.get_id();

    auto result = Dijkstra::run(g, src_id);
    return result.second;
}

double average(vector<float> set)
{
    if(set.empty())
        return 0;

    float sum{};
    float size = static_cast<float>(set.size());
    for(auto i:set){
        sum += i;
    }
    return (double)sum/size;
}
double calculateStandardDeviation(const vector<float>& arr)
{
    double sum{}, mean, standardDeviation{};
    int size = arr.size();

    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }

    mean = sum / size;

    for (int i = 0; i < size; ++i) {
        standardDeviation += pow(arr[i] - mean, 2);
    }
    return sqrt(standardDeviation / size);
}

int main(){
    vector<float> paths;
    for(int i{};i<50;++i){
        paths.push_back(test_path());
    }
    //testing paths
    cout<<"Average lengh of paths across 50 attempts is: "<<average(paths)<<endl;
    cout<<"Standard diviation of those parths is: "<<calculateStandardDeviation(paths)<<endl;
    //testing HeapDijskra against Dijskra with cpp standard library priority queue
    vector<float> times_dijskra,times_pq_dijskra,times_heap_disqra;
    for(int i{};i<50;++i){
        double test{};
        auto result = time_test(test);
        times_dijskra.push_back(test);
        times_pq_dijskra.push_back(result.first);
        times_heap_disqra.push_back(result.second);
    }
    cout<<"Average time of Dijskra was: "<<average(times_dijskra)<<endl;
    cout<<"Average time of priority queue Dijskra was: "<<average(times_pq_dijskra)<<endl;
    cout<<"Average time of custom heap  Dijskra was: "<<average(times_heap_disqra)<<endl;

}
