#ifndef ENCRIPTACION_H
#define ENCRIPTACION_H

unsigned char rotarIzquierda(unsigned char byte, int n);
unsigned char rotarDerecha(unsigned char byte, int n);
unsigned char aplicarXOR(unsigned char byte, unsigned char clave);
void encriptar(unsigned char* datos, int longitud, int n, unsigned char clave);
void desencriptar(unsigned char* datos, int longitud, int n, unsigned char clave);

#endif // ENCRIPTACION_H
