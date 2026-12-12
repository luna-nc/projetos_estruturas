#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <cctype>
using namespace std;
// Inicializar, vazio, insercao, remocao e impressao
struct Elemento{
	char Operador[10]; 
	float Numero;
	Elemento *Prox;
};
//	FIFO -> First In, First Out 
struct Fila{
	Elemento *inicio, *fim;
	int total;
};
// LIFO -> Last In, First Out
struct Pilha{
	Elemento *topo;
	int total;
};

void ini_fila(Fila *F){
	F->inicio = NULL;
	F->fim = NULL;
	F->total = 0;
}

void ini_pilha(Pilha *P){
	P->topo = NULL;
	P->total = 0;
}

bool fila_vazia(Fila *F){
	return (F->inicio == NULL);
}

bool pilha_vazia(Pilha *P){
	return (P->topo == NULL);
}

Elemento * criar_elemento(const char* Op, float Num){
	Elemento *Ret;
	Ret = (Elemento *) malloc(sizeof(Elemento));
		
	if (Ret !=NULL){
		strcpy(Ret->Operador, Op);
		Ret->Numero = Num;
		Ret->Prox = NULL;
	}
	
	return Ret;
}

void imprimir(Elemento *E){
	Elemento *Aux = E;
	if(Aux!=NULL){
		if (strcmp(Aux->Operador, "#") == 0){ //N?ero
			cout<<Aux->Numero;	
		} else{
			cout<<Aux->Operador;	
		}
		imprimir(Aux->Prox);
	}
}
//FIFO - First In, First Out
//Enqueue (Queue = fila!!)
void enfileirar(Fila *F, const char* Op, float Num){
	Elemento *ptE;
	ptE = criar_elemento(Op, Num);
	
	if (ptE !=NULL){
		if (fila_vazia(F)){
			//Atualiza in?io e fim
			F->inicio = ptE;			
		} else {
			//Atualiza o fim
			F->fim->Prox = ptE;				
		}
		F->fim = ptE;
		++F->total;
	}	
}

//Dequeue
Elemento * desenfileirar(Fila *F){
	Elemento *Ret = NULL;
	
	if (!fila_vazia(F)){
		Ret = F->inicio;
		if (F->inicio == F->fim) {
			//1 elemento
			F->inicio = NULL;
			F->fim = F->inicio;
		} else {
			//Mais de 1 elemento
			F->inicio = F->inicio->Prox;
		}
		--F->total;			
	}
	
	return Ret;
}

//LIFO - Last In, First Out
//Push (Stack = pilha!!)
void empilhar(Pilha *P, Elemento *E){
	if (E != NULL){
		if (!pilha_vazia(P)){		
			//Atualiza o fim
			E->Prox = P->topo;	
		}	
		P->topo = E;		
		++P->total;
	}	
}

//Pop
Elemento * desempilhar(Pilha *P){
	Elemento *Ret = NULL;
	
	if (!pilha_vazia(P)){
		Ret = P->topo;
		P->topo = P->topo->Prox;		
		--P->total;			
	}
	
	return Ret;
}

Fila clonar_fila(Fila *F) {
    Fila F_clone;
    ini_fila(&F_clone);
    Elemento *aux = F->inicio;
    
    while (aux != NULL) {
        enfileirar(&F_clone, aux->Operador, aux->Numero);
        aux = aux->Prox;
    }
    
    return F_clone;
}

void liberar_fila(Fila *F, Elemento *elem){
	if(elem!=NULL){
		Elemento *aux = desenfileirar(F);
		free(aux);
		liberar_fila(F,elem->Prox);
	}
}

void cadastrar_Expressao(Fila *F){
	char exp;
	// Limpa a fila antiga se houver
	while(!fila_vazia(F)){
		Elemento *rem = desenfileirar(F);
		free(rem);
	}
	
	cin.ignore();
	cout << "Digite a expressao: ";
	
	while (cin >> noskipws >> exp && exp != '\n'){		
		if (isdigit(exp) && exp!=' '){
			float num = 0;
			// Devolve o digito para ser lido como numero completo
			cin.unget(); 
			cin >> num;
			enfileirar(F, "#", num);
		} else {
			char str[4] = "";
			str[0] = exp;
			str[1] = '\0';
			char proximo = cin.peek(); // acumula para a aproxima leitura
			if ((exp == '>' || exp == '<' || exp == '!' || exp == '=') && proximo == '=') {
				cin.get(exp); // Consome o '=' do buffer
				str[1] = '=';
				str[2] = '\0';
			}
			enfileirar(F, str, 0);
		}
	}
}

int analise_parenteses(Fila *f){
	int error = 0;
	Elemento *elem;
	Fila FAux;
	Pilha p;
	ini_fila(&FAux);
	ini_pilha(&p);
	FAux = clonar_fila(f);
	
	while (!fila_vazia(&FAux) && error == 0){
		elem = desenfileirar(&FAux);
		if (strcmp(elem->Operador, "(") == 0){
			empilhar(&p, elem);
		} else if (strcmp(elem->Operador, ")") == 0){
			if (!pilha_vazia(&p)){
				Elemento *rem = desempilhar(&p);
				free(rem);
			} else {
				error = 1;
			}
		}
	}
	
	if(p.total != 0){
		error = 1;
	}
	
	return !error;
}

int obter_precedencia(const char* operador) {
    int precedencia = 0;
    
    if (strcmp(operador, "(") == 0 || strcmp(operador, ")") == 0) {
        precedencia = 5;
    } else if (strcmp(operador, "*") == 0 || strcmp(operador, "/") == 0) {
        precedencia = 4;
    } else if (strcmp(operador, "+") == 0 || strcmp(operador, "-") == 0) {
        precedencia = 3;
    } else if (strcmp(operador, ">") == 0 || strcmp(operador, "<") == 0 || 
               strcmp(operador, ">=") == 0 || strcmp(operador, "<=") == 0) {
        precedencia = 2;
    } else if (strcmp(operador, "=") == 0 || strcmp(operador, "==") == 0 || strcmp(operador, "!=") == 0) {
        precedencia = 1;
    }
    
    return precedencia;
}

float calcular_operacao(float num1, float num2, const char *op){
	float resultado =0.0;
	
	if(strcmp(op, "+") == 0){
		resultado = num1 + num2;
	}else if(strcmp(op, "-") == 0){
		resultado = num1 - num2;	
	} else if(strcmp(op, "*") == 0){
		resultado = num1 * num2;
	} else if(strcmp(op, "/") == 0){
		if(num2 !=0){
			resultado = num1/num2;
		} else {
			cout << "erro, n�o existe divis�o por 0"<<endl;
		}	
	} else if(strcmp(op, ">") == 0){
		resultado = (num1 > num2) ? 1.0 : 0.0;	
	} else if(strcmp(op, "<") == 0){
		resultado = (num1 < num2) ? 1.0 : 0.0;
	} else if(strcmp(op, "=") == 0 || strcmp(op, "==") == 0){
		resultado = (num1 == num2) ? 1.0 : 0.0;
	} else if(strcmp(op, "!=") == 0){
		resultado = (num1 != num2) ? 1.0 : 0.0;
	} else if(strcmp(op, ">=") == 0){
		resultado = (num1 >= num2) ? 1.0 : 0.0;
	} else {
		resultado = (num1 <= num2) ? 1.0 : 0.0;	
	}
	
	return resultado;
}

void resolver_pilhas(Pilha *pNum, Pilha *pOp) {
    if ((!pilha_vazia(pOp) && pNum->total >= 2)){
        Elemento *num2 = desempilhar(pNum);
        Elemento *num1 = desempilhar(pNum);
        Elemento *op = desempilhar(pOp);
        //Integracao com a funcionalidade 2
        num1->Numero = calcular_operacao(num1->Numero, num2->Numero, op->Operador);
        num1->Prox = NULL;
        empilhar(pNum, num1);
        // Liberacao da memoria
        free(num2);
        free(op);
    }
}

float calcular_Expressao(Fila *F) {
    float ret = 0.0;
    Pilha PNum, POp;
    Fila FAux;
    ini_fila(&FAux);
    ini_pilha(&PNum);
    ini_pilha(&POp);
    FAux=clonar_fila(F);
    
    while (!fila_vazia(&FAux)) {
        Elemento *Elem = desenfileirar(&FAux);
        Elem->Prox = NULL;
        if (strcmp(Elem->Operador, "#") == 0) {
            empilhar(&PNum, Elem);
        } else if (strcmp(Elem->Operador, "(") == 0) {
            empilhar(&POp, Elem);
        } else {
            bool fechaParen = (strcmp(Elem->Operador, ")") == 0);
            while (!pilha_vazia(&POp) && strcmp(POp.topo->Operador, "(") != 0 &&
                  (fechaParen || obter_precedencia(Elem->Operador) <= obter_precedencia(POp.topo->Operador))) {
                resolver_pilhas(&PNum, &POp);
            }
            if (fechaParen) {
                if (!pilha_vazia(&POp) && strcmp(POp.topo->Operador, "(") == 0) {
                    Elemento *rem = desempilhar(&POp);
                    free(rem);
                }
            } else {
                empilhar(&POp, Elem);
            }
        }
    }
    
    while (!pilha_vazia(&POp)) {
        resolver_pilhas(&PNum, &POp);
    }
    
    if (!pilha_vazia(&PNum)) {
        Elemento *resElem = desempilhar(&PNum);
        ret = resElem->Numero;
        free(resElem);
    }
    
    return ret;
}

//prototipo de funcao, necessarios para recurcao entre <Expr> e <Termo>
bool Expr(Elemento **atual);
bool Termo(Elemento **atual);

bool OpArit(Elemento **atual) {
    bool ret = false;
    
    if (*atual != NULL) {
        if (strcmp((*atual)->Operador, "+") == 0 || strcmp((*atual)->Operador, "-") == 0 ||
            strcmp((*atual)->Operador, "*") == 0 || strcmp((*atual)->Operador, "/") == 0) {
            *atual = (*atual)->Prox;
            /*
				*atual = (*atual)->Prox; => serve para avancar para o proximo elemento (token) 
				da fila, depois que o elemento atual eh reconhecido e validado. Ou seja, cada 
				funcao que verifica um elemento da gramatica atua como um "consumidor" daquele token.
			*/
            ret = true;
        }
    }
    
    return ret;
}

bool OpRel(Elemento **atual) {
    bool ret = false;
    
    if (*atual != NULL) {
        if (strcmp((*atual)->Operador, "==") == 0 || strcmp((*atual)->Operador, "!=") == 0 ||
            strcmp((*atual)->Operador, "<") == 0  || strcmp((*atual)->Operador, ">") == 0  ||
            strcmp((*atual)->Operador, "<=") == 0 || strcmp((*atual)->Operador, ">=") == 0) {
            *atual = (*atual)->Prox;
            ret = true;
        }
    }
    
    return ret;
}

bool Op(Elemento **atual) {
	return (OpArit(atual) || OpRel(atual));
}

bool Numero(Elemento **atual) {
    bool ret = false;
    
    if (*atual != NULL) {
        if (strcmp((*atual)->Operador, "#") == 0) {
            *atual = (*atual)->Prox;
            ret = true;
        }
    }
    
    return ret;
}

bool Expr(Elemento **atual) {
    bool ret = false;
    
    if (Termo(atual)) {
        if (*atual != NULL && Op(atual)) {
            ret = Expr(atual);
        } else {
            ret = true;
        }
    }
    
    return ret;
}

bool Termo(Elemento **atual) {
    bool ret = false;
    
    if (*atual != NULL) {
        if (strcmp((*atual)->Operador, "(") == 0) {
            *atual = (*atual)->Prox;
            if (Expr(atual)) {
                if (*atual != NULL && strcmp((*atual)->Operador, ")") == 0) {
                    *atual = (*atual)->Prox;
                    ret = true;
                }
            }
        } else {
            ret = Numero(atual);
        }
    }
    
    return ret;
}

bool analise_sintatica(Fila *F) {
    bool ret = false;
    
    if (F->inicio != NULL) {
    	Fila FAux = clonar_fila(F);
        Elemento *atual = FAux.inicio;
        if (strcmp(atual->Operador, "#") == 0 || strcmp(atual->Operador, "(") == 0) {
	        if (Expr(&atual) && atual == NULL) {
	            ret = true;
	        }
	    }
	    liberar_fila(&FAux, FAux.inicio);
    }
    
    return ret;
}

void menu(Fila *F){
	int op = 0;
	bool parenteses=false, sintaxe=false;

	do{
		cout << "\n\t--- Menu ---\n[1] - Cadastro de expressao\n[2] - Imprimir expressao\n";
		cout << "[3] - Analise de parenteses\n[4] - Analise sintatica\n";
		cout << "[5] - Calculo da expressao\n[0] - Sair\nOpcao: ";
		cin >> op;
		cout<<endl;
		switch (op){	
			case 0: 
				break;
			case 1:
				cadastrar_Expressao(F);
				parenteses=analise_parenteses(F);
				sintaxe=analise_sintatica(F);
				break;
			case 2:
				if(fila_vazia(F)){
					cout << "Nao ha expressao para ser impressa!!";
				} else {
					cout << "- Expressao:\t";
					imprimir(F->inicio);
					cin.ignore();
				}
				
				break;
			case 3: 
				cin.ignore();
				
				if(fila_vazia(F)){
					cout << "Nao ha expressao para ser checada!!";
				} else {	
					cout << "- Verificacao de parenteses: ";
					if (parenteses){
						cout << "certo!";
					} else {
						cout << "errado!";
					}
				}
				
				break;
			case 4:
				cin.ignore();
				
				if(fila_vazia(F)){
					cout << "Nao ha expressao para ser analisada!!";
				} else {
					cout <<"- Expressao sintaticamente: ";
					if(sintaxe){
						cout << "valida!";
					} else {
						cout << "invalida!";
					}
				}
				
				break;
			case 5: 
				cin.ignore();
				
				if(fila_vazia(F) || !(parenteses && sintaxe)){
					cout << "Nao foi possivel calcular a expressao!!";
				} else {
					cout << "- Resultado: " << calcular_Expressao(F);
				}
				
				break;
			default:
				cout << "- Opcao invalida!";
		}
		
		cout<<"\n\n";
		system("pause");
		system("cls");
		
	} while (op != 0);
}

int main(){
	setlocale(LC_ALL, "Portuguese");
	Fila F;
	ini_fila(&F);
	menu(&F);
	return 0;
}
