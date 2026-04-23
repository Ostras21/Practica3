#ifndef LZ78_H
#define LZ78_H

struct EntradaDic {
    int prefijo;
    char caracter;
};

struct ParLZ78 {
    int indice;
    char caracter;
};

int comprimirLZ78(const char* texto, int longitud, ParLZ78*& pares);
char* descomprimirLZ78(const ParLZ78* pares, int numPares, int& longReconstruida);

#endif // LZ78_H
