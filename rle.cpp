#include "rle.h"

std::string comprimirRLE(const std::string& texto) { //recibe el texto original y lo devuelve comprimido, & referencial el texto mas no lo copia
    std::string resultado = ""; //se empieza a construir el texto, empieza vacio

    if (texto.empty()) return resultado;

    int i = 0;
    while (i < texto.size()) { //se recorre el texto de izquierda a derecha
        char letraActual = texto[i]; //se guarda la letra en la posicion i
        int contador = 1;   //se empieza el contador en q porque al menos aparece 1 vez esa letra

        while (i + contador < texto.size() && texto[i + contador] == letraActual) { //si encuentra la misma letra suma, sino, para
            contador++;
        }

        resultado += std::to_string(contador) + letraActual; //agrega el numero convertido mas la letra
        i += contador; //salta i p0osiciones para no reprocesar letras
    }

    return resultado; //devuelve el texto comprimido
}

std::string descomprimirRLE(const std::string& comprimido) {
    std::string resultado = "";

    int i = 0;
    while (i < comprimido.size()) { //recorre todo el texto comprimido
        std::string numStr = "";

        while (i < comprimido.size() && comprimido[i] >= '0' && comprimido[i] <= '9') { //lee los digitos 1 a 1 y los acumula
            numStr += comprimido[i];
            i++;
        }

        int cantidad = std::stoi(numStr); //conversion
        char letra = comprimido[i]; //guardamos la letra y avanzamos i
        i++;

        for (int j = 0; j < cantidad; j++) { //se repite la letra n veces segun la cantidad
            resultado += letra;
        }
    }

    return resultado;
}
