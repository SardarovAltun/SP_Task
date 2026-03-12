#include "lib.hpp"

Graph::Graph(size_t size) : n(size), mas(size) {}

const vector<pair<size_t, size_t>>& Graph::operator[] (size_t v) const {return mas[v];}
vector<pair<size_t, size_t>>& Graph::operator[] (size_t v) {return mas[v];}

//Добавление рёбер в маs
void Graph::add_mas(size_t a, size_t b, size_t weight) {
    mas[a].push_back({b, weight});// a -> b
    mas[b].push_back({a, weight});// b -> a
}

size_t Graph::size() const {return n;}

void Graph::input(int inp) {
    while (true) {
        size_t v = read_number(inp);
        if (v == SIZE_MAX) break;

        size_t u = read_number(inp);
        size_t weight = read_number(inp);
        if (u == SIZE_MAX || weight == SIZE_MAX) {
            cerr << "Failed input " << u << ' ' << weight << endl;
            exit(1);
        }
        if (u >= n || v >= n) {
            cerr << "Failed input " << v << ' ' << u << endl;
            exit(1);
        }
        add_mas(v, u, weight);
    }
}

size_t read_number(int inp) {
    char c;
    size_t number = 0;
    ssize_t count;

    while ((count = read(inp, &c, 1)) > 0) {
        if (c >= '0' && c <= '9') {
            number = c - '0';
            break;
        }
    }

    if (count <= 0) return SIZE_MAX;

    while((count = read(inp, &c, 1)) > 0) {
        if (!(c >= '0' && c <= '9')) break;
        number = number * 10 + (c - '0');
    }

    return number;
}

void Graph::output() const {
    for (size_t v = 0; v < mas.size(); v++) {
        cout << "Вершина " << v << ":\n";
        for (const auto& [to, weight] : mas[v]) {
            cout << "-->" << to << " вес " << weight << endl;
        }
    }
    cout << endl;
}
