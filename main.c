#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #define PYTHON "venv\\Scripts\\python.exe"
#else
    #define PYTHON "./venv/bin/python"
#endif

int main() {

    system(PYTHON " Graficos/comparacoes_x_tamanho.py");
    system(PYTHON " Graficos/consumo_memoria.py");
    system(PYTHON " Graficos/distribuicao.py");
    system(PYTHON " Graficos/movimentacoes_x_tamanho.py");
    system(PYTHON " Graficos/tamanho_x_tempo.py");
    
    return 0;
}