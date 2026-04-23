#include "lz78.h"
#include <cstring>

// ─── COMPRESIÓN ───────────────────────────────────────────────────────────────


//creamos el diccionario con memoria din[amica
int comprimirLZ78(const char* texto, int longitud, ParLZ78*& pares) { //el & significa que la funcion puede modificarl el puntero desde afuera
    int capacidadDic = 10;
    int tamDic = 0;            //cuantas entradas hay actualmente
    EntradaDic* diccionario = new EntradaDic[capacidadDic];  //crea el dic en m din


    int capacidadPares = 10;
    int numPares = 0; //cuantos pares se han generado hasta el momento
    pares = new ParLZ78[capacidadPares]; //se asigna la memoria al puntero que viene de afuera

    int i = 0; // i pos act
    while (i < longitud) {
        int indiceEncontrado = 0; //guarda el indice de la frase m[as larga encontrada hasta ahora
        int ultimoIndice = 0;  //ind temp, se actualiza cuando hay una coincidencia

        while (i < longitud) { //este ciclo intenta extender la frase actual, i x i
            char c = texto[i]; //caracter que agregamos a la frase.
            bool encontrado = false; //si se encuentra algo en el diccionario

            for (int j = 0; j < tamDic; j++) { //recorre todo el dic, buscando una entrada que tenga el mismo pref y el mismo caracter que c
                if (diccionario[j].prefijo == indiceEncontrado && diccionario[j].caracter == c) {
                    ultimoIndice = j + 1;   //busca mismo prefijo y caracter, si hay actualiza
                    encontrado = true;
                    break;  //para de buscar al encontrar coincidencia
                }
            }
            //reedimensionamiento de pares
            if (!encontrado) {  //arreglo de pares por si no encuentra y hay que agregar nueva entrada al dic
                if (numPares >= capacidadPares) {  //Esto es el redimensionamiento dinámico. Si el arreglo se llena, crea uno nuevo del doble de tamaño, copia todo, libera el viejo y apunta al nuevo. Lo mismo aplica para el diccionario.
                    capacidadPares *= 2;
                    ParLZ78* temp = new ParLZ78[capacidadPares];
                    for (int k = 0; k < numPares; k++) temp[k] = pares[k];
                    delete[] pares;
                    pares = temp; //apuntamos al nuevo arreglo
                }
                pares[numPares].indice = indiceEncontrado; //indice de la drase mas larga encontrada
                pares[numPares].caracter = c; // c es el caracter que no se pudo ahregar a la frase
                numPares++;  //aumenta cont de pares

                if (tamDic >= capacidadDic) {  //redimensionamiento de diccionario
                    capacidadDic *= 2;
                    EntradaDic* temp = new EntradaDic[capacidadDic];
                    for (int k = 0; k < tamDic; k++) temp[k] = diccionario[k];
                    delete[] diccionario;
                    diccionario = temp;
                }
                diccionario[tamDic].prefijo = indiceEncontrado;
                diccionario[tamDic].caracter = c;          //agrega nueva entradaa de prefijo, caracter
                tamDic++;

                i++;  //siguieente caracter
                break; //salimos para crear una nueva frase
            }

            indiceEncontrado = ultimoIndice;  //Si encontró la frase, actualizamos indiceEncontrado y avanzamos i para intentar extender más la frase.
            i++;
        }


    }

    delete[] diccionario;  //se libera la memoria
    return numPares;  //retornamos cuantos pares se generaron
}

// ─── DESCOMPRESIÓN ────────────────────────────────────────────────────────────
char* descomprimirLZ78(const ParLZ78* pares, int numPares, int& longReconstruida) {  //retorna char reconst en m dinamica.
    int capacidadDic = 10;
    int tamDic = 0;  //entradas
    EntradaDic* diccionario = new EntradaDic[capacidadDic];

    int capacidadResultado = 100;
    char* resultado = new char[capacidadResultado];  //arreglo donde construimos el rexto recuperado
    longReconstruida = 0;  //cuanto caracteres llevamos, inicia en 0

    for (int i = 0; i < numPares; i++) {  //se procesa cada par
        int indice = pares[i].indice;  //ind, prefijo en el dic
        char c = pares[i].caracter;  //caracter que extiend la frase

        // Reconstruir la frase usando el diccionario, se reconstruye con un arreglo temmporal
        int tamFrase = 0;
        int capacidadFrase = 10;
        char* frase = new char[capacidadFrase];

        if (c != '\0') {  //ponemos c al final porque se hace hacia atras
            frase[tamFrase++] = c;
        }

        int idx = indice;
        while (idx != 0) {
            if (tamFrase >= capacidadFrase) {
                capacidadFrase *= 2;
                char* temp = new char[capacidadFrase];
                for (int k = 0; k < tamFrase; k++) temp[k] = frase[k];
                delete[] frase;
                frase = temp;
            }
            frase[tamFrase++] = diccionario[idx - 1].caracter; //restamos 1 porque los índices empiezan en 1 pero el arreglo en 0
            idx = diccionario[idx - 1].prefijo; //se salta al preff anterior, cuando idx = 0 es porque estamos en el inicio
        }               //la frase queda al reves

        // La frase está al revés, invertirla, 'swap'
        for (int a = 0, b = tamFrase - 1; a < b; a++, b--) {   //a al inicio, b al final y van de punta a centro
            char tmp = frase[a];
            frase[a] = frase[b];
            frase[b] = tmp;
        }

        // Agregar frase al resultado, si no tiene espacio lo redimensionamos, agregamos cada caracter de la frase al resultado
        while (longReconstruida + tamFrase >= capacidadResultado) {
            capacidadResultado *= 2;
            char* temp = new char[capacidadResultado];
            for (int k = 0; k < longReconstruida; k++) temp[k] = resultado[k];
            delete[] resultado;
            resultado = temp;
        }
        for (int k = 0; k < tamFrase; k++) {
            resultado[longReconstruida++] = frase[k];
        }

        // Agregar entrada al diccionario
        if (tamDic >= capacidadDic) { //Agregamos la entrada al diccionario igual que en la compresión

            capacidadDic *= 2;
            EntradaDic* temp = new EntradaDic[capacidadDic];
            for (int k = 0; k < tamDic; k++) temp[k] = diccionario[k];
            delete[] diccionario;
            diccionario = temp;
        }
        diccionario[tamDic].prefijo = indice;
        diccionario[tamDic].caracter = (c != '\0') ? c : frase[tamFrase > 0 ? tamFrase - 1 : 0]; //si el caracter es nulo se usa el ultimo car de la frase
        tamDic++;

        delete[] frase; //liberamos la memoria de ffrase temporal
    }

    resultado[longReconstruida] = '\0';
    delete[] diccionario; //liberamos memoria
    return resultado; //texto reconstruido
}
