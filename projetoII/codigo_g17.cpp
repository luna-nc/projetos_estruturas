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

bool Fila_vazia(Fila *F){
	return (F->inicio == NULL);
}

bool Pilha_vazia(Pilha *P){
	return (P->topo == NULL);
}

Elemento * Criar_Elemento(const char* Op, float Num){
	Elemento *Ret;
	Ret = (Elemento *) malloc(sizeof(Elemento));
		
	if (Ret !=NULL){
		strcpy(Ret->Operador, Op);
		Ret->Numero = Num;
		Ret->Prox = NULL;
	}
	
	return Ret;
}

void Imprimir(Elemento *E){
	Elemento *Aux;
	cout << endl << "IMPRESSAO:\n\t";
		
	for(Aux = E;Aux!=NULL;Aux = Aux->Prox){
		if (strcmp(Aux->Operador, "#") == 0){ //N?ero
			cout<<Aux->Numero;	
		} else{
			cout<<Aux->Operador;	
		}
		if(Aux->Prox != NULL){
			cout << " ";
		}
	}
	cout<<endl;
}
//FIFO - First In, First Out
//Enqueue (Queue = fila!!)
void Enfileirar(Fila *F, const char* Op, float Num){
	Elemento *ptE;
	ptE = Criar_Elemento(Op, Num);
	
	if (ptE !=NULL){
		if (Fila_vazia(F)){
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
Elemento * Desenfileirar(Fila *F){
	Elemento *Ret = NULL;
	
	if (!Fila_vazia(F)){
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
void Empilhar(Pilha *P, Elemento *E){
	if (E != NULL){
		if (!Pilha_vazia(P)){		
			//Atualiza o fim
			E->Prox = P->topo;	
		}	
		P->topo = E;		
		++P->total;
	}	
}

//Pop
Elemento * Desempilhar(Pilha *P){
	Elemento *Ret = NULL;
	
	if (!Pilha_vazia(P)){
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
        Enfileirar(&F_clone, aux->Operador, aux->Numero);
        aux = aux->Prox;
    }
    
    return F_clone;
}

void cadastrar_expressao(Fila *F){
	char exp;
	// Limpa a fila antiga se houver
	while(!Fila_vazia(F)){
		Elemento *rem = Desenfileirar(F);
		free(rem);
	}
	
	cin.ignore();
	cout << "Digite a express�o: ";
	
	while (cin >> noskipws >> exp && exp != '\n'){		
		if (isdigit(exp) && exp!=' '){
			float num = 0;
			// Devolve o digito para ser lido como numero completo
			cin.unget(); 
			cin >> num;
			Enfileirar(F, "#", num);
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
			Enfileirar(F, str, 0);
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
	
	while (!Fila_vazia(&FAux) && error == 0){
		elem = Desenfileirar(&FAux);
		if (strcmp(elem->Operador, "(") == 0){
			Empilhar(&p, elem);
		} else if (strcmp(elem->Operador, ")") == 0){
			if (!Pilha_vazia(&p)){
				Elemento *rem = Desempilhar(&p);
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

int Obter_precedencia(const char* operador) {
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

float Calcular_operacao(float num1, float num2, const char *op){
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

void Resolver_pilhas(Pilha *pNum, Pilha *pOp) {
    if ((!Pilha_vazia(pOp) && pNum->total >= 2)){
        Elemento *num2 = Desempilhar(pNum);
        Elemento *num1 = Desempilhar(pNum);
        Elemento *op = Desempilhar(pOp);
        //Integracao com a funcionalidade 2
        num1->Numero = Calcular_operacao(num1->Numero, num2->Numero, op->Operador);
        num1->Prox = NULL;
        Empilhar(pNum, num1);
        // Liberacao da memoria
        free(num2);
        free(op);
    }
}

float calcular_expressao(Fila *F) {
    float ret = 0.0;
    Pilha PNum, POp;
    Fila FAux;
    ini_fila(&FAux);
    ini_pilha(&PNum);
    ini_pilha(&POp);
    FAux=clonar_fila(F);
    
    while (!Fila_vazia(&FAux)) {
        Elemento *Elem = Desenfileirar(&FAux);
        Elem->Prox = NULL;
        if (strcmp(Elem->Operador, "#") == 0) {
            Empilhar(&PNum, Elem);
        } else if (strcmp(Elem->Operador, "(") == 0) {
            Empilhar(&POp, Elem);
        } else {
            bool fechaParen = (strcmp(Elem->Operador, ")") == 0);
            while (!Pilha_vazia(&POp) && strcmp(POp.topo->Operador, "(") != 0 &&
                  (fechaParen || Obter_precedencia(Elem->Operador) <= Obter_precedencia(POp.topo->Operador))) {
                Resolver_pilhas(&PNum, &POp);
            }
            if (fechaParen) {
                if (!Pilha_vazia(&POp) && strcmp(POp.topo->Operador, "(") == 0) {
                    Elemento *rem = Desempilhar(&POp);
                    free(rem);
                }
            } else {
                Empilhar(&POp, Elem);
            }
        }
    }
    
    while (!Pilha_vazia(&POp)) {
        Resolver_pilhas(&PNum, &POp);
    }
    
    if (!Pilha_vazia(&PNum)) {
        Elemento *resElem = Desempilhar(&PNum);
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
        Elemento *atual = F->inicio;
        if (Numero(&atual) || strcmp(atual->Operador, "(") == 0) {
		    
		    cout << "\nInicio da analise:";
        	Imprimir(atual);

        	bool resultadoExpr = Expr(&atual);

        	cout << "\nRetorno de Expr: " << resultadoExpr;
        	cout << "\nAtual == NULL: " << (atual == NULL);
		    
	        if (Expr(&atual) && atual == NULL) {
	            ret = true;
	        }
	    }
    }
    
    return ret;
}

void menu(Fila *F){
	int op = 0;
	bool parenteses=false, sintaxe=false;

	do{
		cout << "\n\t--- Menu ---\n[1] - Cadastro de expressao\n[2] - Imprimir expressao\n";
		cout << "[3] - Analise de parenteses\n[4] - Analise Sintatica\n";
		cout << "[5] - Calculo da expressao\n[0] - Sair\nOpcao: ";
		cin >> op;
		
		switch (op){	
			case 0: 
				break;
			case 1:
				cadastrar_expressao(F);
				parenteses=false;
				sintaxe=false;
				break;
			case 2:
				if(Fila_vazia(F)){
					cout << "Nao ha expressao para ser impressa!!\n";
				} else {
					Imprimir(F->inicio);
					cin.ignore();
				}
				
				break;
			case 3: 
				cout << endl;
				cin.ignore();
				
				if(Fila_vazia(F)){
					cout << "Nao ha expressao para ser checada!!\n";
				} else {	
					parenteses = analise_parenteses(F);
					cout << "- Verificacao de parenteses: ";
					if (parenteses){
						cout << "certo!\n";
					} else {
						cout << "errado!\n";
					}
				}
				
				break;
			case 4:
				cout << endl;
				cin.ignore();
				
				if(Fila_vazia(F)){
					cout << "Nao ha expressao para ser analisada!!\n";
				} else {
					sintaxe = analise_sintatica(F);
					cout <<"- Expressao sintaticamente: ";
					if(sintaxe){
						cout << "valida!\n";
					} else {
						cout << "invalida!\n";
					}
				}
				
				break;
			case 5: 
				cout << endl;
				cin.ignore();
				
				if(Fila_vazia(F) || !(parenteses && sintaxe)){
					cout << "Nao foi possivel calcular a expressao!!\n";
				} else {
					cout << "- Resultado: " << calcular_expressao(F) << endl;
				}
				
				break;
			default:
				cout << "\n- Opcao invalida!\n";
		}
		
		cout<<endl;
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
