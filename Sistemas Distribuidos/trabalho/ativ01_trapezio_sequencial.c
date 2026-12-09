/*
Atividade 01 - trapezio sequencial
calcula a integral de e^x de 0 a 1 pelo metodo do trapezio em um unico processo
*/
#include <stdio.h>
#include <math.h>

// deixei a funcao separada pra ficar facil trocar a f(x) se precisar testar outra
double funcao(double x) {
    return exp(x);
}

/*
Joguei o trapezio numa funcao propria porque vou usar a mesma ideia nas outras atividades.
E basicamente a formula do slide: h * [ f(x0)/2 + f(xn)/2 + soma dos f(xi) do meio ]
*/
double trapezio(double inicio, double fim, int qtd_trap) {
    double base = (fim - inicio) / qtd_trap;

    // divido as duas pontas por 2, que e como elas entram na formula
    double soma = (funcao(inicio) + funcao(fim)) / 2.0;

    // ai vou somando os pontos do meio, com xi = a + i*h
    for (int i = 1; i < qtd_trap; i++) {
        soma += funcao(inicio + i * base);
    }

    // porfim multiplica tudo pelo h
    return soma * base;
}

int main() {
    double inicio = 0.0, fim = 1.0;   // peguei de 0 a 1 pra dar pra comparar com o valor exato
    int qtd_trap = 100;     // 100 trapezios pra dar um valor bom

    double integral = trapezio(inicio, fim, qtd_trap);

    printf("===== Trapezio Sequencial =====\n");
    printf("Intervalo: [%.2f, %.2f]\n", inicio, fim);
    printf("Trapezios (n): %d\n", qtd_trap);
    printf("Base (h): %.6f\n", (fim - inicio) / qtd_trap);
    printf("Integral aproximada: %.6f\n", integral);

    // botei o valor exato pra conferir se a conta bateu no fim
    printf("Valor exato (e - 1): %.6f\n", exp(1.0) - 1.0);

    return 0;
}
