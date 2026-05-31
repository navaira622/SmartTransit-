#pragma once
#include "datastructs/DynamicArray.h"
#include <limits>           //gives access to special numeric values
#include <stdexcept>

template <typename T>
class Graph {
private:
    struct Edge { int to; double weight; };
    DynamicArray<T> vertices;
    DynamicArray< DynamicArray<Edge> > adjacency;
    int indexOf(const T& value) const { for (int i=0;i<vertices.size();++i) if (vertices[i] == value) return i; return -1; }
public:
    void addVertex(const T& value) { if (indexOf(value) >= 0) return; vertices.append(value); adjacency.append(DynamicArray<Edge>()); }
    void addEdge(const T& from, const T& to, double weight) { int a=indexOf(from), b=indexOf(to); if(a<0||b<0) throw std::runtime_error("Graph vertex not found"); adjacency[a].append(Edge{b, weight}); }
    int vertexCount() const { return vertices.size(); }
    double shortestDistance(const T& from, const T& to) const {
        int s=indexOf(from), target=indexOf(to); if(s<0||target<0) throw std::runtime_error("Graph vertex not found");
        const double INF = std::numeric_limits<double>::infinity();
        DynamicArray<double> dist(vertices.size()); DynamicArray<bool> used(vertices.size());
        for(int i=0;i<vertices.size();++i){ dist.append(INF); used.append(false); }
        dist[s]=0.0;
        for(int step=0; step<vertices.size(); ++step){
            int v=-1; double best=INF;
            for(int i=0;i<vertices.size();++i) if(!used[i] && dist[i] < best){ best=dist[i]; v=i; }
            if(v<0) break; used[v]=true;
            for(int e=0;e<adjacency[v].size();++e){ Edge edge=adjacency[v][e]; if(dist[v]+edge.weight < dist[edge.to]) dist[edge.to]=dist[v]+edge.weight; }
        }
        return dist[target];
    }
};
