#include "lib.hpp"

size_t stoer_wagner(const Graph& graph) {
    size_t n = graph.size();
    Graph g = graph;
    vector<bool> alive_array(n, true); //Вершина ещё жива
    size_t min_cut = SIZE_MAX;
    
    //Начало алгоритма по фазам
    for (size_t phase = 1; phase < n; phase++) {
        cout << "Фаза " << phase << ": " << endl;
        vector<bool> in_A(n, false); //Добавили ли уже вершину в А
        vector<size_t> weight_A(n, 0); //Связь вершин с А
        
        size_t alive_count = 0;
        for (size_t i = 0; i < n; i++) {
            if (alive_array[i]) alive_count++;
        }
        
        //1 Пробегаемся по графу и собираем мн-во А и находим s и t
        size_t prev = SIZE_MAX, last = SIZE_MAX;
        cout << "Добавляем вершины в А: ";
        for (size_t iter = 0; iter < alive_count; iter++) {
            size_t sel_v = SIZE_MAX;
            for (size_t i = 0; i < n; i++) {
                if (!alive_array[i] || in_A[i]) continue;
                if (sel_v == SIZE_MAX || weight_A[i] > weight_A[sel_v]) {sel_v = i;}
            }
            
            cout << sel_v << ' ';
            in_A[sel_v] = true;
            prev = last; last = sel_v;
            for (const auto& [to, weight] : g[sel_v]) {
                if (alive_array[to] && !in_A[to]) {weight_A[to] += weight;}
            }
        }
        cout << endl;
        size_t s = prev, t = last;
        size_t phase_cut = weight_A[t];
        if (phase_cut < min_cut) {min_cut = phase_cut;}

        //2 Начинаем слияние двух вершин s и t
        merge_vertices(g, s, t, alive_array); //t сливается в s
        clearing_vertices(g, s, t, alive_array); //Зачищаем у сосдей убитые вершины
        
        cout << "min_cut: " << min_cut << " phase_cut: " << phase_cut << endl;
        g.output();
    }
    return min_cut;
}

void merge_vertices(Graph& g, size_t s, size_t t, vector<bool>& alive_array) {
    for (const auto& [to, weight] : g[t]) {
        if (alive_array[to] && (to != s)) {
            g[s].push_back({to, weight});
            g[to].push_back({s, weight});
        }
    }
    alive_array[t] = false;
    g[t].clear();
    return;
}

void clearing_vertices(Graph& g, size_t s, size_t t, const vector<bool>& alive_array) {
    size_t n = g.size();
    for (size_t i = 0; i < n; i++) {
        if (!alive_array[i]) continue;
        
        vector<size_t> sum_weight(n, 0);
        for (const auto& [to, weight] : g[i]) { 
            if (!alive_array[to]) continue;
            if (to == i) continue;
            sum_weight[to] += weight;
        }

        vector<pair<size_t, size_t>> new_list;
        for (size_t j = 0; j < n; j++) {
            if (sum_weight[j] > 0) {
                new_list.push_back({j, sum_weight[j]});
            }
        }
        g[i] = new_list;
    }
    return;
}
