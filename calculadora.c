#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include "expressao.h"

typedef struct {
    float array_float[512];
    int topo;
} PilhaFloat;

typedef struct {
    char expressao[512];
    int precedencia;
} ItemPilha;

typedef struct {
    ItemPilha itens[512];
    int topo;
} PilhaInfo;

void inicializarPilha(PilhaFloat *p) {
    p->topo = -1;
}

int push(PilhaFloat *p, float valor) {
    if (p->topo < 511) {
        p->topo++;
        p->array_float[p->topo] = valor;
        return 1;
    }
    return 0;
}

float pop(PilhaFloat *p) {
    if (p->topo >= 0) {
        float valor = p->array_float[p->topo];
        p->topo--;
        return valor;
    }
    return 0.0;
}

void inicializarPilhaInfo(PilhaInfo *p) {
    p->topo = -1;
}

int pushInfo(PilhaInfo *p, char *str, int prec) {
    if (p->topo < 511) {
        p->topo++;
        strcpy(p->itens[p->topo].expressao, str);
        p->itens[p->topo].precedencia = prec;
        return 1;
    }
    return 0;
}

void popInfo(PilhaInfo *p, ItemPilha *destino) {
    if (p->topo >= 0) {
        strcpy(destino->expressao, p->itens[p->topo].expressao);
        destino->precedencia = p->itens[p->topo].precedencia;
        p->topo--;
    } else {
        destino->expressao[0] = '\0';
        destino->precedencia = 0;
    }
}

int getPrecedencia(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '^') return 3;
    return 4;
}

int getPrecedenciaSY(char *op) {
    if (strcmp(op, "(") == 0) return 0;
    if (strcmp(op, "+") == 0 || strcmp(op, "-") == 0) return 1;
    if (strcmp(op, "*") == 0 || strcmp(op, "/") == 0 || strcmp(op, "%") == 0) return 2;
    if (strcmp(op, "^") == 0) return 3;
    if (strcmp(op, "sen") == 0 || strcmp(op, "cos") == 0 || strcmp(op, "tg") == 0 || 
        strcmp(op, "log") == 0 || strcmp(op, "raiz") == 0) return 4;
    return -1;
}

float getValorPosFixa(char *StrPosFixa) {
    PilhaFloat pilha;
    inicializarPilha(&pilha);
    char *ptr = StrPosFixa;

    while (*ptr != '\0') {
        if (*ptr == ' ') {
            ptr++;
            continue;
        }

        if (isdigit(*ptr) || *ptr == '.') {
            char *fimNumero;
            float num = strtof(ptr, &fimNumero);
            push(&pilha, num);
            ptr = fimNumero;
        } else {
            if (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/' || *ptr == '^' || *ptr == '%') {
                if (pilha.topo < 1) return 0.0;
                float b = pop(&pilha);
                float a = pop(&pilha);

                switch (*ptr) {
                    case '+': push(&pilha, a + b); break;
                    case '-': push(&pilha, a - b); break;
                    case '*': push(&pilha, a * b); break;
                    case '/': 
                        if (b == 0) return 0.0;
                        push(&pilha, a / b); break;
                    case '%':
                        if (b == 0) return 0.0;
                        push(&pilha, fmod(a, b)); break;
                    case '^': push(&pilha, pow(a, b)); break;
                }
                ptr++;
            } else {
                float b = 0.0;
                float PI = 3.14159265358979323846;
                int avancar = 0;
                if (pilha.topo < 0) return 0.0;

                if (strncmp(ptr, "sen", 3) == 0) {
                    b = pop(&pilha);
                    push(&pilha, sin(b * (PI / 180.0)));
                    avancar = 3;
                } else if (strncmp(ptr, "cos", 3) == 0) {
                    b = pop(&pilha);
                    push(&pilha, cos(b * (PI / 180.0)));
                    avancar = 3;
                } else if (strncmp(ptr, "tg", 2) == 0) {
                    b = pop(&pilha);
                    push(&pilha, tan(b * (PI / 180.0)));
                    avancar = 2;
                } else if (strncmp(ptr, "log", 3) == 0) {
                    b = pop(&pilha);
                    if (b <= 0) return 0.0;
                    push(&pilha, log10(b));
                    avancar = 3;
                } else if (strncmp(ptr, "raiz", 4) == 0) {
                    b = pop(&pilha);
                    if (b < 0) return 0.0;
                    push(&pilha, sqrt(b));
                    avancar = 4;
                }
                if (avancar > 0) ptr += avancar;
                else ptr++;
            }
        }
    }
    return pop(&pilha);
}

char * getFormaInFixa(char *Str) {
    static char resultadoFinal[512];
    PilhaInfo pilha;
    inicializarPilhaInfo(&pilha);
    char *ptr = Str;
    char novo_item_str[512];

    while (*ptr != '\0') {
        if (*ptr == ' ') {
            ptr++;
            continue;
        }

        if (isdigit(*ptr) || *ptr == '.') {
            char *fimNumero;
            float num = strtof(ptr, &fimNumero);
            sprintf(novo_item_str, "%.15g", num);
            pushInfo(&pilha, novo_item_str, 4);
            ptr = fimNumero;
        } else if (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/' || *ptr == '^' || *ptr == '%') {
            if (pilha.topo < 1) return NULL;
            char op = *ptr;
            int prec_op = getPrecedencia(op);
            ItemPilha B, A;
            popInfo(&pilha, &B);
            popInfo(&pilha, &A);

            char *format_A = (A.precedencia < prec_op) ? "(%s)" : "%s";
            char *format_B = "%s";
            if (B.precedencia < prec_op) format_B = "(%s)";
            else if (B.precedencia == prec_op) {
                if (op != '^') format_B = "(%s)";
            }

            char temp_A[512], temp_B[512];
            sprintf(temp_A, format_A, A.expressao);
            sprintf(temp_B, format_B, B.expressao);

            ItemPilha novo_item;
            sprintf(novo_item.expressao, "%s%c%s", temp_A, op, temp_B);
            novo_item.precedencia = prec_op;
            pushInfo(&pilha, novo_item.expressao, novo_item.precedencia);
            ptr++;
        } else {
            int avancar = 0;
            if (pilha.topo < 0) return NULL;
            ItemPilha A;
            if (strncmp(ptr, "sen", 3) == 0) {
                popInfo(&pilha, &A);
                sprintf(novo_item_str, "sen(%s)", A.expressao);
                pushInfo(&pilha, novo_item_str, 4);
                avancar = 3;
            } else if (strncmp(ptr, "cos", 3) == 0) {
                popInfo(&pilha, &A);
                sprintf(novo_item_str, "cos(%s)", A.expressao);
                pushInfo(&pilha, novo_item_str, 4);
                avancar = 3;
            } else if (strncmp(ptr, "tg", 2) == 0) {
                popInfo(&pilha, &A);
                sprintf(novo_item_str, "tg(%s)", A.expressao);
                pushInfo(&pilha, novo_item_str, 4);
                avancar = 2;
            } else if (strncmp(ptr, "log", 3) == 0) {
                popInfo(&pilha, &A);
                sprintf(novo_item_str, "log(%s)", A.expressao);
                pushInfo(&pilha, novo_item_str, 4);
                avancar = 3;
            } else if (strncmp(ptr, "raiz", 4) == 0) {
                popInfo(&pilha, &A);
                sprintf(novo_item_str, "raiz(%s)", A.expressao);
                pushInfo(&pilha, novo_item_str, 4);
                avancar = 4;
            }
            if (avancar > 0) ptr += avancar;
            else ptr++;
        }
    }

    if (pilha.topo != 0) return NULL;
    ItemPilha result;
    popInfo(&pilha, &result);
    strcpy(resultadoFinal, result.expressao);
    return resultadoFinal;
}

char * getFormaPosFixa(char *Infixa) {
    static char saida[512];
    PilhaInfo pilhaOp;
    inicializarPilhaInfo(&pilhaOp);
    saida[0] = '\0';
    char *ptr = Infixa;
    char token[512];

    while (*ptr != '\0') {
        if (*ptr == ' ') {
            ptr++;
            continue;
        }

        if (isdigit(*ptr) || *ptr == '.') {
            char *fimNum;
            float num = strtof(ptr, &fimNum);
            char numStr[64];
            sprintf(numStr, "%.15g ", num);
            strcat(saida, numStr);
            ptr = fimNum;
        } else if (*ptr == '(') {
            pushInfo(&pilhaOp, "(", 0);
            ptr++;
        } else if (*ptr == ')') {
            ItemPilha op;
            while (pilhaOp.topo >= 0) {
                popInfo(&pilhaOp, &op);
                if (strcmp(op.expressao, "(") == 0) break;
                strcat(saida, op.expressao);
                strcat(saida, " ");
            }
            if (pilhaOp.topo >= 0) {
                 ItemPilha topo;
                 popInfo(&pilhaOp, &topo);
                 if (getPrecedenciaSY(topo.expressao) == 4) {
                     strcat(saida, topo.expressao);
                     strcat(saida, " ");
                 } else {
                     pushInfo(&pilhaOp, topo.expressao, topo.precedencia);
                 }
            }
            ptr++;
        } else if (isalpha(*ptr)) {
            char func[10];
            int len = 0;
            if (strncmp(ptr, "sen", 3) == 0) len = 3;
            else if (strncmp(ptr, "cos", 3) == 0) len = 3;
            else if (strncmp(ptr, "tg", 2) == 0) len = 2;
            else if (strncmp(ptr, "log", 3) == 0) len = 3;
            else if (strncmp(ptr, "raiz", 4) == 0) len = 4;
            
            if (len > 0) {
                strncpy(func, ptr, len);
                func[len] = '\0';
                pushInfo(&pilhaOp, func, 4);
                ptr += len;
            } else ptr++;
        } else if (strchr("+-*/%^", *ptr)) {
            char opStr[2] = {*ptr, '\0'};
            int prec = getPrecedenciaSY(opStr);
            while (pilhaOp.topo >= 0) {
                ItemPilha topo = pilhaOp.itens[pilhaOp.topo];
                int precTopo = getPrecedenciaSY(topo.expressao);
                if (precTopo > prec || (precTopo == prec && *ptr != '^')) {
                    ItemPilha temp;
                    popInfo(&pilhaOp, &temp);
                    strcat(saida, temp.expressao);
                    strcat(saida, " ");
                } else break;
            }
            pushInfo(&pilhaOp, opStr, prec);
            ptr++;
        } else ptr++;
    }

    while (pilhaOp.topo >= 0) {
        ItemPilha temp;
        popInfo(&pilhaOp, &temp);
        strcat(saida, temp.expressao);
        strcat(saida, " ");
    }
    
    int len = strlen(saida);
    if (len > 0 && saida[len-1] == ' ') saida[len-1] = '\0';
    
    return saida;
}