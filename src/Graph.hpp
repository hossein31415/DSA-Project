#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "HashTable.hpp"

// Mutators return false on invalid input and leave the graph unchanged.
class Graph {
public:
    bool addNode(int number);
    bool addEdge(int a, int b, int cost);
    bool updateEdge(int a, int b, int cost);
    bool closeEdge(int a, int b);
    bool openEdge(int a, int b);
    // TODO: declare removeEdge.
    bool removeEdge(int a, int b);
    bool hasNode(int number) const;
    bool hasEdge(int a, int b) const;
    void dfsOrder(DynamicList<int>& order);
    void bestCafes(const DynamicList<int>& participants, DynamicList<int>& best);

    void printDfsOrder();
    void printFairMeetingNodes(const DynamicList<int>& participants);

    void setFairMode();
    bool setWeightedMode(double alpha);
    void dfsOrder(DynamicList<int>& order);
    void bestCafes(DynamicList<int>& participants_ , DynamicList<int>& best);
    bool removeEdge(int u,int v);


    template <typename Visitor>
    void forEachNode(Visitor visit) const
    {
        for (auto* item= allNodes_.head(); item != nullptr;  item = item->next)
        {
            visit(static_cast<const Node&>(*item->value));
        }
    }
private:
    HashTable nodes_;
    Node* start_ = nullptr;
    DynamicList<Node*> allNodes_;

    double alpha_ = 1.0;     // 1.0 = fair mode
    int graphVersion_ = 0;

    //void dfs(Node* node);
    void dfs(Node* node, DynamicList<Node*>& visited, DynamicList<int>& order);
    void invalidateDijkstraCache();


// TODO: private helpers (visited reset, distance computation).
    static constexpr double kScoreTolerance = 1e-6; //اینو تو استارت کیت -9 بود و تو فایل پروژه -6 یادم باشه بپرسم

    static Edge* findEdge(Node* from, const Node* to);  
    bool findStreet(int a, int b, Edge*& forward, Edge*& backward) const;
    bool setClosed(int a, int b, bool closed);
    void ensureDistances(Node* source);

};

#endif