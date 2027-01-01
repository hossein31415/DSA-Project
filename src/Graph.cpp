#include "Graph.hpp"
#include "DynamicList.hpp"
#include <iostream>
using namespace std;
//اضافه کردن یک کافه
bool Graph::addNode(int number) 
{
    if (hasNode(number))
    {
        return false;
    }
    Node* node = new Node(number);
    nodes_.insert(node);
    allNodes_.insertSorted(
        node, 
        [](const Node* x, const Node* y) 
        {
            return x->number < y->number;
        }
    );
    if (start_ == nullptr)
        start_ = node;
    invalidateDijkstraCache();
    return true;
}

// باید اول هر کافه باشه بعدش باید ببینیم یالی هست بینشون یا نه بعدش هم اگر نبود اضافه می کنیم
// وزن یال هم نمیتونه منفی باشه منطقا
bool Graph::addEdge(int a, int b, int cost)
{
    Node* u = nodes_.find(a);
    Node* v = nodes_.find(b);

    if (u== nullptr || v == nullptr ||  u==v || cost <0)
    {
        return false;
    }
    if (findEdge(u,v) != nullptr )
    {
        return false;
    }

    u->edges.pushBack(Edge { v, cost, false});
    v->edges.pushBack (Edge{ u, cost,false});

    invalidateDijkstraCache();

    return true;   
}


//داخل لیست یال های یکی از کافه ها می چرخیم ببینیم آیا یالی هست که با اون یکی کافه مرتبطش کنه 
//اگر یالی بین شون بود آدرس اون یال رو میدیم بیرون و گرنه نال
Edge* Graph::findEdge(Node* u, const Node* v) 
{
    for (auto* item = u->edges.head(); item != nullptr; item = item->next)
    {
        if (item->value.target == v)
        {
            return &item->value;
        }

    }
    return nullptr;
}

//به جای اینکه آدرس یال رو بده میاد برای ما دوتا کافه و خیابون یا یال بین دو کافه رو میگه کجاست البته به شرط وجود
bool Graph::findStreet(int a, int b, Edge*& from, Edge*& to) const
{
    Node* u = nodes_.find(a);
    Node* v = nodes_.find(b);

    if (u == nullptr || v == nullptr)
    {
        return false;
    }
    from = findEdge(u, v);
    to = findEdge(v,u);
    return from != nullptr && to != nullptr;
}

// به کمک فایند استریت میاد ببینه بین دوکافه یالی هست یا نه
bool Graph::hasEdge(int a, int b) const {
    Edge* from= nullptr;
    Edge* to = nullptr;
    return findStreet(a, b, from, to);
}

//بروزرسانی هزینه
bool Graph::updateEdge(int a, int b, int cost) 
{
    Edge* from = nullptr;
    Edge* to = nullptr;
    if (cost<0 || !findStreet(a, b,from,to))
    {
        return false;
    }
    if (from->cost != cost) 
    {
        from->cost = cost;
        to->cost = cost;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::removeEdge(int a, int b) 
{
    if (!hasEdge(a,b))
        return false;
    Node* u  = nodes_.find(a);
    Node* v = nodes_.find(b);
    u->edges.removeFirstIf(  [v](Edge& e) { return e.target == v;}  );
    v->edges.removeFirstIf(  [u](Edge& e) { return e.target == u; }  );
    invalidateDijkstraCache();
    return true;
}


bool Graph::closeEdge(int a, int b) 
{
    Edge* from = nullptr;
    Edge* to = nullptr;
    if (!findStreet(a, b, from, to))
    {
        return false;
    }
    if (from->closed == false)
    {
        from->closed = true;
        to->closed = true;

        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::openEdge(int a, int b) 
{
    Edge* from = nullptr;
    Edge* to = nullptr;
    if (!findStreet(a, b, from, to))
    {
        return false;
    }
    if (from->closed == true)
    {
        from->closed = false;
        to->closed = false;

        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::hasNode(int number) const 
{
    bool res = (nodes_.find(number) != nullptr);
    return res;
}

void Graph::printDfsOrder() 
{
    //TODO ERFAN
}
 
void printList(const DynamicList<int>& list) 
{
     for (auto* item = list.head(); item != nullptr; item = item->next) {
        if (item != list.head()) {
            std::cout << ' ';
        }

        std::cout << item->value;
    }

    std::cout << '\n';
}
void Graph::printFairMeetingNodes(const DynamicList<int>& participants)
{
    DynamicList<int> best;
    bestCafes(participants, best);
    if (best.isEmpty()) 
        cout << "\n";
    else printList(best);
}

void Graph::setFairMode() 
{
    alpha_ = 1.0;
}

bool Graph::setWeightedMode(double alpha)
{
    if (!(alpha >= 0.0 && alpha <= 1.0)) 
        return false;
    alpha_ = alpha;
    return true;
}

void Graph::invalidateDijkstraCache() 
{
    graphVersion_ = graphVersion_ + 1;
}

// void Graph::dfs(Node* node) {
//     // TODO: skip closed edges; reset visited afterwards.
// }
void Graph::dfs(Node* node,DynamicList<Node*>& visited,DynamicList<int>& order){
    if (node== nullptr)
    {
        return;
    }
    //خب اول بررسی میکنم که خالی نباشه ولی اگه خالی نبودش باید بازدیدای قبلی رو بررسی کنیم 
    for (auto* item = visited.head(); item != nullptr; item = item->next)
    {
        if (item->value == node){
            return;
        }
    }

    //اگه تا به اینجا برسه پس قبلا بازدید نشده بوده دیگه پس الان میزنیم بازدید شده 
    visited.pushBack(node);
    order.pushBack(node->number);

    //الان که خودش اوکیه باید بریم ببینیم گراف های همسایه شو هم به صورت بازگشتی صدا بزنیم 
    for (auto* item = node->edges.head(); item != nullptr; item = item->next) {

        Edge& edge = item->value;

        if (!edge.closed) {
            dfs(edge.target, visited, order);
        }
    }
    
    
}


void Graph::dfsOrder(DynamicList<int>& order) {
    // 1. پاک کردن خروجی قبلی
    order.clear();
    


    // 2. ساخت لیست visited
    DynamicList<Node*> visited;

    // 3. بررسی خالی نبودن گراف
    if (start_ == nullptr){
    return;
    }

    // 4. شروع DFS از start_
    dfs(start_, visited, order);
}

void Graph::printDfsOrder() {
    DynamicList<int> order;

    dfsOrder(order);

    bool first = true;

    printList(order);

   
}


//محاسبه کوتاه ترین فاصله از کافه مبدا تا هر کدام از کافه ها
void Graph::ensureDistances(Node* source)
{
    if (source->dijkstraCacheVersion== graphVersion_)
    {
        return; //قبلا بررسی کردم
    }

    for (auto* item = allNodes_.head(); item != nullptr; item = item->next)
    {
        item->value->tentative = -1;
        item->value->settled = false;
    }
    source->tentative = 0;
    //این تنتیتیو رو حسین نزاشته بود من به کلاس نود اضافه کردم تا هر دفعه نزدیک ترین فاصله رو تا اون کافه حساب کنه  
    while (true)
    {
        Node* closest = nullptr;
        for (auto* item = allNodes_.head(); item != nullptr; item = item->next)
        {
            // سدلد برای این هست که اگر نزدیک ترین فاصبله یک کافه با کافه مبدا حساب شده بود و قطعی بود دیگه بررسی نکنیم و در کنار تنتیتیو ازش استفاده کردم
            Node* node = item->value;
            if (!node->settled && node->tentative >= 0 && (closest == nullptr || node->tentative < closest->tentative))  // نزدیک ترین کافه پیدا نشده و باید اولین کافه مورد بررسی یا نزدیک تر از بقیه کافه ها بود 
            {
                closest = node;
            }
        }
        if (closest == nullptr) // دور آخر حلقه هست
            break;
        closest->settled = true;// هر دفعه یم فاصله رو قطعی می کنیم

        for (auto* item = closest->edges.head(); item != nullptr; item = item->next)
        {
            Edge& edge = item->value;
            if (edge.closed || edge.target->settled) //اگه خیابون بسته‌ست یا قطعی شده میریم سراغ یال بعد
                continue;

            long long candidate = closest->tentative + edge.cost;

            if (edge.target->tentative < 0 || candidate < edge.target->tentative) //اگر تا حالا بررسی نشده یا فاصله کوتاه تری هست تنتیتیو برابر کاندید میشه
            {
                edge.target->tentative = candidate;
            }
        }
    }
    source->dijkstraResults.clear();
    for (auto* item = allNodes_.head(); item != nullptr; item = item->next) 
    {
        source->dijkstraResults.pushBack(DijkstraResult{ item->value->number, item->value->tentative });
    }
    source->dijkstraCacheVersion = graphVersion_;
}

struct Scored
{
    int number;
    double score;
};

void Graph::bestCafes(const DynamicList<int>& participants, DynamicList<int>& best) 
{
    if (participants.isEmpty())
        return;

    using Cursor = DynamicList<DijkstraResult>::Item*;
    DynamicList<Cursor> cursors;
    for (auto* item = participants.head(); item != nullptr ; item=item->next) 
    {
        Node* source = nodes_.find(item->value);
        if (source == nullptr) 
            return;
        ensureDistances(source);
        cursors.pushBack(source->dijkstraResults.head());
    }

  
    DynamicList<Scored> scores;
    double minimum = 0.0;
    const long long n = participants.size();

    for (auto* cafe = allNodes_.head(); cafe != nullptr; cafe = cafe->next)
    {
        bool reachable = true;
        long long total = 0;
        long double differences = 0;
        for (auto* i = cursors.head(); i != nullptr && reachable; i = i->next) 
        {
            const long long di = i->value->value.distance;
            if (di < 0) 
            {
                reachable = false;
                break;
            }
            total += di;
            for (auto* j = i->next; j != nullptr; j = j->next)
            {
                const long  long dj = j->value->value.distance;
                if (dj >= 0) differences += di > dj ? di - dj : dj - di;
            }
        }

        if (reachable) 
        {
            double fair;
            if (n > 1)
            {
                fair = static_cast<double>(differences / (n * (n - 1) / 2));
            }
            else
            {
                fair = 0.0;
            }
            const double average = static_cast<double>(total)/n;
            const double score = alpha_ * fair + (1.0 - alpha_) * average;
            if (scores.isEmpty() || score < minimum)
            {
                minimum = score;
            }
            scores.pushBack(Scored{ cafe->value->number,score});
        }

        for (auto* i = cursors.head(); i != nullptr; i = i->next)
        {
            i->value = i->value->next;
        }
    }

    for (auto* item = scores.head() ; item != nullptr; item = item->next) 
    {
        if (item->value.score - minimum  <= kScoreTolerance) 
        {
            best.pushBack(item->value.number);
        }
    }
}