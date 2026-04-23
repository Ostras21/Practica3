#include <iostream>
#include <fstream>   //lectura y escritura de archivos
#include <string>
#include <cstring>
#include <stdexcept>
#include "rle.h"
#include "lz78.h"
#include "encriptacion.h"

// ─── LEER ARCHIVO ─────────────────────────────────────────────────────────────
std::string leerArchivo(const std::string& nombreArchivo) {
    if (nombreArchivo.empty()) {  //vacio
        throw std::invalid_argument("El nombre del archivo no puede estar vacio");      //error
    }

    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {   //modo lectura
        throw std::runtime_error("No se pudo abrir el archivo: " + nombreArchivo);  //error
    }

    std::string contenido((std::istreambuf_iterator<char>(archivo)),    //lee usando iteradores
                          std::istreambuf_iterator<char>());
    archivo.close();

    if (contenido.empty()) {
        throw std::runtime_error("El archivo esta vacio: " + nombreArchivo);
    }

    return contenido;
}

// ─── ESCRIBIR ARCHIVO ─────────────────────────────────────────────────────────
void escribirArchivo(const std::string& nombreArchivo, const std::string& contenido) {  //modo escritura.si no crea, si si reescribe
    std::ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        throw std::runtime_error("No se pudo crear el archivo: " + nombreArchivo);
    }
    archivo << contenido;  //escribe
    archivo.close();
}

// ─── VALIDAR PARAMETROS ───────────────────────────────────────────────────────
void validarParametros(int n, int clave) {
    if (n < 1 || n > 7) {
        throw std::out_of_range("La rotacion debe estar entre 1 y 7. Valor ingresado: " + std::to_string(n));
    }
    if (clave < 0 || clave > 255) {
        throw std::out_of_range("La clave XOR debe estar entre 0 y 255. Valor ingresado: " + std::to_string(clave));
    }
}

// ─── FLUJO RLE ────────────────────────────────────────────────────────────────
void flujoRLE(const std::string& textoOriginal, int n, unsigned char clave) {  //recibe el texto o, la rotacion y la clave xor
    // 1. Comprimir
    std::string comprimido = comprimirRLE(textoOriginal);
    if (comprimido.empty()) {
        throw std::runtime_error("RLE: la compresion produjo un resultado vacio"); //si el resultado esta vacio lanza e
    }
    std::cout << "\n[RLE] Comprimido (" << comprimido.size() << " chars): "
              << comprimido.substr(0, 50) << "..." << std::endl;

    // 2. Encriptar
    unsigned char* datos = new unsigned char[comprimido.size()];   //copia el texto comprimido a un arreglo de bytes usgnchr
    for (int i = 0; i < (int)comprimido.size(); i++) datos[i] = comprimido[i];   //se usa unsigned porque la encrip trabaja a nivel de bits
    encriptar(datos, comprimido.size(), n, clave);
    std::cout << "[RLE] Encriptado (primeros bytes): ";
    for (int i = 0; i < 10 && i < (int)comprimido.size(); i++)
        std::cout << (int)datos[i] << " ";
    std::cout << std::endl;     //encripta todo el arreglo

    // Guardar encriptado en binario
    std::ofstream archivoEnc("salida_encriptada_rle.txt", std::ios::binary);   //std::ios::binary no modific los bytes al guardar
    archivoEnc.write((char*)datos, comprimido.size());
    archivoEnc.close();

    // 3. Desencriptar
    desencriptar(datos, comprimido.size(), n, clave);  //convierte el arreglo de bytes a string
    std::string desencriptado(datos, datos + comprimido.size());
    delete[] datos;

    // 4. Descomprimir
    std::string recuperado = descomprimirRLE(desencriptado);

    // 5. Verificar
    std::cout << "[RLE] Recuperado (" << recuperado.size() << " chars): "
              << recuperado.substr(0, 50) << "..." << std::endl;

    if (textoOriginal == recuperado) {   //verifica resultado y original
        std::cout << "[RLE] OK: texto recuperado correctamente" << std::endl;
        escribirArchivo("salida_final_rle.txt", recuperado);
        std::cout << "[RLE] Resultado guardado en salida_final_rle.txt" << std::endl;
    } else {
        throw std::runtime_error("RLE: el texto recuperado no coincide con el original");
    }
}

// ─── FLUJO LZ78 ───────────────────────────────────────────────────────────────
void flujoLZ78(const std::string& textoOriginal, int n, unsigned char clave) {
    const char* textoC = textoOriginal.c_str();
    int longitud = textoOriginal.size();

    // 1. Comprimir
    ParLZ78* pares = nullptr;  //omprime y obtiene los pares, sino se generaron pares sal exceept
    int numPares = comprimirLZ78(textoC, longitud, pares);
    if (numPares == 0 || pares == nullptr) {
        throw std::runtime_error("LZ78: la compresion produjo un resultado vacio");
    }
    std::cout << "\n[LZ78] Pares generados: " << numPares << std::endl;

    // Convertir pares a bytes
    int tamBytes = numPares * (sizeof(int) + sizeof(char)); //lz78 genera int, char, no bytes directos, y se convierten a bytes
    unsigned char* datos = new unsigned char[tamBytes];
    int pos = 0;
    for (int i = 0; i < numPares; i++) {
        memcpy(datos + pos, &pares[i].indice, sizeof(int));  //memcpcy copia los bytes del entero al arreglo
        pos += sizeof(int);  //lleva la pos actual al arreglo de bytes
        datos[pos++] = (unsigned char)pares[i].caracter;
    }
    delete[] pares;

    // 2. Encriptar bytes
    encriptar(datos, tamBytes, n, clave);
    std::cout << "[LZ78] Encriptado (primeros bytes): ";
    for (int i = 0; i < 10 && i < tamBytes; i++)
        std::cout << (int)datos[i] << " ";
    std::cout << std::endl;

    // Guardar encriptado
    std::ofstream archivoEnc("salida_encriptada_lz78.txt", std::ios::binary);
    archivoEnc.write((char*)datos, tamBytes);
    archivoEnc.close();

    // 3. Desencriptar y reconstruir a partir de bytes
    desencriptar(datos, tamBytes, n, clave);

    // Reconstruir pares desde bytes
    ParLZ78* paresRecuperados = new ParLZ78[numPares];
    pos = 0;
    for (int i = 0; i < numPares; i++) {
        memcpy(&paresRecuperados[i].indice, datos + pos, sizeof(int));
        pos += sizeof(int);
        paresRecuperados[i].caracter = (char)datos[pos++];
    }
    delete[] datos;

    // 4. Descomprimir
    int longReconstruida = 0;
    char* recuperado = descomprimirLZ78(paresRecuperados, numPares, longReconstruida);
    delete[] paresRecuperados;

    if (recuperado == nullptr) {
        throw std::runtime_error("LZ78: la descompresion fallo"); //si el resultado es nulo lanza except
    }

    // 5. Verificar
    std::string recuperadoStr(recuperado, longReconstruida);
    delete[] recuperado;  //convierte a str y libera memoria

    std::cout << "[LZ78] Recuperado (" << recuperadoStr.size() << " chars): "
              << recuperadoStr.substr(0, 50) << "..." << std::endl;

    if (textoOriginal == recuperadoStr) {   //verifica original y resultado y libera memoria.
        std::cout << "[LZ78] OK: texto recuperado correctamente" << std::endl;
        escribirArchivo("salida_final_lz78.txt", recuperadoStr);
        std::cout << "[LZ78] Resultado guardado en salida_final_lz78.txt" << std::endl;
    } else {
        throw std::runtime_error("LZ78: el texto recuperado no coincide con el original");
    }
}

// ─── MENÚ PRINCIPAL ───────────────────────────────────────────────────────────
int main() {
    int opcion = 0;

    do {
        std::cout << "\n=== Practica 3 - Compresion y Encriptacion ===" << std::endl;
        std::cout << "1. RLE" << std::endl;
        std::cout << "2. LZ78" << std::endl;
        std::cout << "0. Salir" << std::endl;
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        if (opcion == 1 || opcion == 2) {
            try {
                std::string nombreArchivo;
                std::cout << "Ruta del archivo de entrada: ";
                std::cin.ignore();
                std::getline(std::cin, nombreArchivo);

                int n, claveInt;
                std::cout << "Rotacion de bits (1-7): ";
                std::cin >> n;
                std::cout << "Clave XOR (0-255): ";
                std::cin >> claveInt;

                // Excepcion 1 y 2: validar parametros
                validarParametros(n, claveInt);

                unsigned char clave = (unsigned char)claveInt;

                // Excepcion 3: archivo no existe o vacio
                std::string texto = leerArchivo(nombreArchivo);
                std::cout << "Archivo leido: " << texto.size() << " caracteres" << std::endl;
                std::cout << "Primeros 50 chars: " << texto.substr(0, 50) << std::endl;

                // Excepcion 4: compresion o verificacion falla
                if (opcion == 1) flujoRLE(texto, n, clave);
                else             flujoLZ78(texto, n, clave);

            } catch (const std::out_of_range& e) {
                std::cout << "\n[ERROR de rango] " << e.what() << std::endl;
            } catch (const std::invalid_argument& e) {
                std::cout << "\n[ERROR de argumento] " << e.what() << std::endl;
            } catch (const std::runtime_error& e) {
                std::cout << "\n[ERROR de ejecucion] " << e.what() << std::endl;
            } catch (...) {
                std::cout << "\n[ERROR desconocido] Ocurrio un error inesperado" << std::endl;
            }

        } else if (opcion != 0) {
            std::cout << "Opcion invalida." << std::endl;
        }

    } while (opcion != 0);

    return 0;
}
