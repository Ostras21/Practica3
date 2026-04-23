#include "encriptacion.h"

// ─── ROTACIÓN DE BITS ─────────────────────────────────────────────────────────
unsigned char rotarIzquierda(unsigned char byte, int n) {
    n = n % 8;
    return (byte << n) | (byte >> (8 - n));
}

unsigned char rotarDerecha(unsigned char byte, int n) {
    n = n % 8;
    return (byte >> n) | (byte << (8 - n));
}

// ─── XOR ─────────────────────────────────────────────────────────────────────
unsigned char aplicarXOR(unsigned char byte, unsigned char clave) {
    return byte ^ clave;
}

// ─── ENCRIPTACIÓN COMPLETA ────────────────────────────────────────────────────
void encriptar(unsigned char* datos, int longitud, int n, unsigned char clave) {
    for (int i = 0; i < longitud; i++) {
        datos[i] = rotarIzquierda(datos[i], n);
        datos[i] = aplicarXOR(datos[i], clave);
    }
}

// ─── DESENCRIPTACIÓN COMPLETA ─────────────────────────────────────────────────
void desencriptar(unsigned char* datos, int longitud, int n, unsigned char clave) {
    for (int i = 0; i < longitud; i++) {
        datos[i] = aplicarXOR(datos[i], clave);
        datos[i] = rotarDerecha(datos[i], n);
    }
}
