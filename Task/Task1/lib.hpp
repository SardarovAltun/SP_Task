#ifndef LIB_HPP
#define LIB_HPP

#include <iostream>
#include <vector>
#include <utility>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

using namespace std;

//Graph.hpp
size_t read_number(int inp);
class Graph {
private:
    size_t n; //Кол-во вершин графа
    vector<vector<pair<size_t, size_t>>> mas;

public:
    Graph(size_t size = 0);

    const vector<pair<size_t, size_t>>& operator[] (size_t v) const;
    vector<pair<size_t, size_t>>& operator[] (size_t v);
    //Добавление рёбер в mas
    void add_mas(size_t a, size_t b, size_t weight);
    size_t size() const;
    void input(int inp);
    void output() const;
};

//Stoer-Wagner.hpp
void clearing_vertices(Graph& g, size_t s, size_t t, const vector<bool>& alive_array);
void merge_vertices(Graph& g, size_t s, size_t t, vector<bool>& alive_array);
size_t stoer_wagner(const Graph& graph);
#endif
