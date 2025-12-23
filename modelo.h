


#ifndef MODELO_H
#define MODELO_H

#include <vector>
#include <chrono>

using namespace std;



/*	Prácticas de Informática Gráfica

	Grupos C y D				Curso 2023-24
 	
	Codigo base para la realización de las practicas de IG
	
	Estudiante: 

=======================================================
	G. Arroyo, J.C. Torres 
	Dpto. Lenguajes y Sistemas Informticos
	(Univ. de Granada)

 This program is free software; you can redistribute it and/or
 modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 2
 of the License, or (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details 
 http://www.gnu.org/copyleft/gpl.html

=======================================================

	 modelo.h
*/

/**
	Funcion de redibujado. Se ejecuta con los eventos postRedisplay
**/


void Dibuja (void);

/**
	Funcion de fondo
**/
void idle (int v);

/**
	Funcion de inicializacion del modelo y de las variables globales
**/
void initModel ();





//Funcion para cambiar el modo de dibujo
void setModo(int M);

//Funcion de animacion

void update(int value);


//Funcion para inicializar el tiempo


void initTimer();


//Funcion para dibujar las normales de los objetos 

void setdrawNormales();




class Objeto3D 
{ 

private:

unsigned int texturaID;


public: 

    Objeto3D() : texturaID(0) {}
    virtual void draw() = 0; // Dibuja el objeto
    bool asignarTextura(const char* archivo_nombre);
    void activarTextura();

}; 




extern bool modoAnimacion;


struct Vector3 {
    float x, y, z;

    // Constructor
    Vector3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}

    // Operaciones básicas entre vectores
    Vector3 operator-(const Vector3& v) const {
        return Vector3(x - v.x, y - v.y, z - v.z);
    }

    Vector3 operator+(const Vector3& v) const {
        return Vector3(x + v.x, y + v.y, z + v.z);
    }

    Vector3& operator+=(const Vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    Vector3 operator/(float scalar) const {
        return Vector3(x / scalar, y / scalar, z / scalar);
    }

    // Normalización del vector
    void normalizacion() {
        float length = std::sqrt(x * x + y * y + z * z);
        if (length > 0) {
            x /= length;
            y /= length;
            z /= length;
        }
    }

    // Producto vectorial
    static Vector3 producvec(const Vector3& v1, const Vector3& v2) {
        return Vector3(
            v1.y * v2.z - v1.z * v2.y,
            v1.z * v2.x - v1.x * v2.z,
            v1.x * v2.y - v1.y * v2.x
        );
    }
};


class Esfera : public Objeto3D {
public:
    vector<Vector3> vertices;
    vector<int> caras;
    std::vector<std::pair<float, float>> texCoords;

    Esfera(float radio, int slices, int stacks);

    void draw() ;


};



class Planeta : public Objeto3D {
private:
    Esfera esfera;  // Objeto Esfera
    float anguloOrbitario;  // Ángulo de la órbita
    float anguloRotacion;  // Ángulo de rotación sobre su propio eje
    float velocidadOrbitario;  // Velocidad de movimiento orbital
    float velocidadRotacion;  // Velocidad de rotación sobre su propio eje
    float radioOrbital;  // Distancia al Sol
    float segmentosxz;
    std::chrono::steady_clock::time_point tiempoInicio;  // Declaración de tiempoInicio
    

    


    

    public:

    // Constructor de la clase Planeta
    Planeta(float radioEsfera, float radioOrbital, int slices, int stacks, float velocidadOrbit, float velocidadRot);
       
    void drawOrbita(float r, int num_segments);
    
    // Método para mover el planeta alrededor del Sol
    void mover();


    //Metodo para mover el planeta sobre su propio eje

    void rotarSobreEje();

    //Funcion para aumentar la velocidad del planeta
    void aumentarVelocidadOrbital(float factor);

    // Método para dibujar el planeta (con su rotación y órbita)
    void draw();

};


int pick(int x, int y,int * i );
void actualizarColorSeleccionado(int  i, int  componente);



extern Planeta mercurio;   // Mercurio
extern Planeta venus;     // Venus
extern Planeta tierra;     // Tierra
extern Planeta marte;    // Marte
extern Planeta jupiter;  // Júpiter
extern Planeta saturno; // Saturno
extern Planeta urano;  // Urano
extern Planeta neptuno;// Neptuno

#endif
