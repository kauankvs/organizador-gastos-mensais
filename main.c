#include <stdio.h>

#define MAX_GASTOS 50
#define TOTAL_CATEGORIAS 4

// Nomes das categorias
char CATEGORIAS[TOTAL_CATEGORIAS][20] = {
    "Alimentacao",
    "Moradia",
    "Transporte",
    "Lazer"
};

void exibir_menu(float receita, int qtd_gastos) {
    printf("\n-- MENU\n");
    
    if (receita > 0) {
        printf("\nReceita: R$ %.2f  |  Gastos: %d/%d\n", receita, qtd_gastos, MAX_GASTOS);
    } else {
        printf("\nReceita: não informada\n");
    }
    printf("\n1 - Informar receita\n");
    printf("2 - Registrar gasto\n");
    printf("3 - Listar gastos\n");
    printf("4 - Ver relatório\n");
    printf("5 - Limpar tudo\n");
    printf("6 - Alterar limites\n");
    printf("7 - Ver limites\n");
    printf("0 - Sair\n");
    printf("Escolha: ");
}

int ler_opcao(void) {
    int op;
    scanf("%d", &op);
    return op;
}

void registrar_receita(float *receita) {
    float valor;
    int confirma;

    printf("\nINFORMAR RECEITA:\n");

    if (*receita > 0) {
        printf("Receita atual: R$ %.2f\n", *receita);
        printf("Substituir? (1=Sim / 0=Nao): ");
        scanf("%d", &confirma);
        if (!confirma) return;
    }

    printf("Nova receita mensal (R$): ");
    scanf("%f", &valor);
    
    if (valor <= 0) {
        printf("Valor invalido! Receita nao alterada.\n");
        return;
    }

    *receita = valor;
    printf("Receita de R$ %.2f registrada!\n", *receita);
}

void listar_gastos(float gastos_valor[], int gastos_categoria[], int qtd_gastos) {
    int i;

    printf("\nLISTA DE GASTOS:\n");

    if (qtd_gastos == 0) {
        printf("Nenhum gasto registrado.\n");
        return;
    }

    printf("Nro     Categoria     Valor\n");

    for (i = 0; i < qtd_gastos; i++) {
        printf("%d     %s     R$ %.2f\n", i + 1, CATEGORIAS[gastos_categoria[i] - 1], gastos_valor[i]);
    }
}

void ver_limites(float limites[]) {
    int i;
    printf("\nLIMITES POR CATEGORIAS:\n");
    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        printf("%s: %.1f%%\n", CATEGORIAS[i], limites[i] * 100);
    }
}

void alterar_limites(float limites[]) {
    int i;
    float novo_limite;
    
    printf("\nALTERAR LIMITES:\n");
    
    printf("\nDigite os novos limites (%)\n");
    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        printf("%s (atual: %.2f%%): ", CATEGORIAS[i], limites[i] * 100);
        scanf("%f", &novo_limite);
        if (novo_limite >= 0 && novo_limite <= 100) {
            limites[i] = novo_limite / 100.0f;
        } else {
            printf("Limite invalido! Mantendo o atual.\n");
        }
    }
    
    printf("\nNovos limites definidos:\n");
    ver_limites(limites);
}

void calcular_totais(float gastos_valor[], int gastos_categoria[], int qtd_gastos, float *total_gasto, float *total_lazer) {
    int i;
    *total_gasto = 0.0f;
    *total_lazer = 0.0f;

    for (i = 0; i < qtd_gastos; i++) {
        *total_gasto += gastos_valor[i];

        if (gastos_categoria[i] == 4) {
            *total_lazer += gastos_valor[i];
        }
    }
}

float calcular_saldo(float receita, float total_gasto) {
    return receita - total_gasto;
}

void exibir_relatorio(float receita, float gastos_valor[], int gastos_categoria[], int qtd_gastos, float limites[]) {
    float total_gasto, total_lazer, saldo;
    float totais_cat[TOTAL_CATEGORIAS];
    int i;

    printf("\nRELATÓRIO COMPLETO:\n");

    calcular_totais(gastos_valor, gastos_categoria, qtd_gastos, &total_gasto, &total_lazer);
    saldo = calcular_saldo(receita, total_gasto);

    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        totais_cat[i] = 0.0f;
    }
    
    for (i = 0; i < qtd_gastos; i++) {
        totais_cat[gastos_categoria[i] - 1] += gastos_valor[i];
    }

    printf("Receita: R$ %.2f\n", receita);
    printf("Total gasto: R$ %.2f\n", total_gasto);
    printf("Saldo: R$ %.2f\n", saldo);

    printf("\nGastos por categoria:\n");
    
    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        
        float percentual = 100.0f;
        if (receita > 0) {
            percentual = (totais_cat[i] / receita) * 100.0f;
        }

        printf("%s: R$ %.2f (%.1f%%", CATEGORIAS[i], totais_cat[i], percentual);
        
        if (percentual > limites[i] * 100) {
            printf(" | Acima do limite de %.2f%%)", limites[i] * 100);
        } else {
            printf(" | Dentro do limite de %.2f%%)", limites[i] * 100);
        }

        printf("\n");
    }

    if (saldo >= 0) {
        printf("\nSituação: Positiva (R$ %.2f abaixo)\n", saldo);
    } else {
        printf("\nSituação: Negativa (R$ %.2f acima)\n", -saldo);
    }
}

void limpar_tudo(float *receita, float gastos_valor[], int gastos_categoria[], int *qtd_gastos, float limites[]) {
    int i;

    *receita = 0.0f;
    *qtd_gastos = 0;

    for (i = 0; i < MAX_GASTOS; i++) {
        gastos_valor[i] = 0.0f;
        gastos_categoria[i] = 0;
    }

    limites[0] = 0.30f;
    limites[1] = 0.40f;
    limites[2] = 0.20f;
    limites[3] = 0.10f;

    printf("\n");
}

void registrar_gasto(float *receita, float gastos_valor[], int gastos_categoria[], int *qtd_gastos, float limites[]) {
    int i, cat;
    float val;

    printf("\nREGISTRAR GASTO:\n");

    if (*qtd_gastos >= MAX_GASTOS) {
        printf("Limite de %d gastos atingido!\n", MAX_GASTOS);
        return;
    }

    printf("Valor (R$): ");
    scanf("%f", &val);

    if (val < 0) {
        printf("Valor inválido!\n");
        return;
    }

    printf("\nCategoria:\n");

    for (i = 0; i < TOTAL_CATEGORIAS; i++) {
        printf("%d - %s\n", i + 1, CATEGORIAS[i]);
    }

    printf("Escolha: ", TOTAL_CATEGORIAS);
    scanf("%d", &cat);

    if (cat < 1 || cat > TOTAL_CATEGORIAS) {
        printf("Categoria inválida!\n");
        return;
    }

    gastos_valor[*qtd_gastos] = val;
    gastos_categoria[*qtd_gastos] = cat;
    (*qtd_gastos)++;

    printf("Gasto registrado: R$ %.2f em %s\n", val, CATEGORIAS[cat - 1]);
}

void executar(float receita, float gastos_valor[], int gastos_categoria[], int qtd_gastos, float limites[]) {
    int opcao;

    exibir_menu(receita, qtd_gastos);
    opcao = ler_opcao();

    switch (opcao) {
        case 1:
            registrar_receita(&receita);
            break;

        case 2:
            registrar_gasto(&receita, gastos_valor, gastos_categoria, &qtd_gastos, limites);
            break;

        case 3:
            listar_gastos(gastos_valor, gastos_categoria, qtd_gastos);
            break;

        case 4:
            exibir_relatorio(receita, gastos_valor, gastos_categoria, qtd_gastos, limites);
            break;

        case 5:
            limpar_tudo(&receita, gastos_valor, gastos_categoria, &qtd_gastos, limites);
            break;

        case 6:
            alterar_limites(limites);
            break;

        case 7:
            ver_limites(limites);
            break;

        case 0:
            printf("\nEncerrando o programa!\n");
            return;

        default:
            printf("\nOpção inválida! Tente novamente.\n");
    }

    executar(receita, gastos_valor, gastos_categoria, qtd_gastos, limites);
}

int main(void) {
    float receita = 0.0f;
    float gastos_valor[MAX_GASTOS] = {0};
    int gastos_categoria[MAX_GASTOS] = {0};
    int qtd_gastos = 0;

    float limite_alimentacao = 0.30f;
    float limite_moradia = 0.40f;
    float limite_transporte = 0.20f;
    float limite_lazer = 0.10f;

    float limites[TOTAL_CATEGORIAS] = {limite_alimentacao, limite_moradia, limite_transporte, limite_lazer};

    printf("\nORGANIZADOR DE GASTOS MENSAIS");

    limpar_tudo(&receita, gastos_valor, gastos_categoria, &qtd_gastos, limites);

    executar(receita, gastos_valor, gastos_categoria, qtd_gastos, limites);

    return 0;
}