//Требуется реализовать на языке C++ 
//1) структуру данных для представления взвешенного неориентированного графа (ВНГ)
//2) алгоритм Штёра-Вагнера поиска наименьшего разреза в ВНГ. 
//Код должен компилироваться и запускаться под Linux, необходимы скрипты сборки (Makefile) и набор тестов.

#include "lib.hpp"

int main(int argc, char **argv) {
    if (argc < 3) {
        cerr << "Not enough input and output file\n";
        return 1;
    }

    char* in_file = argv[1]; char* out_file = argv[2];
    int inp = open(in_file, O_RDONLY);
    int out = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (inp == -1 || out == -1) {
        cerr << "Open error\n";
        return 1;
    }
    dup2(out, STDOUT_FILENO);
    
    size_t n = read_number(inp);
    if (n == SIZE_MAX || n == 1) {
        cerr << "Failed read n\n";
        return 1;
    }
    Graph graph(n);
    graph.input(inp);
    cout << "Изначальный граф: " << endl;
    graph.output();
    
    size_t cut = stoer_wagner(graph);
    cout << "Минимальный разрез графа: " << cut << endl;
    
    close(inp);
    close(out);
    return 0;
}
