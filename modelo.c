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

=======================================================/
modulo modelo.c
    Representación del modelo
    Funciones de dibujo
    Función Idle

*/
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>		// Libreria de utilidades de OpenGL
#include "practicasIG.h"
#include <vector>
#include <string>
#include "lector-jpg.h"

using namespace std;


bool pintarNormales=false;
bool modoAnimacion = true;

// Variable para controlar el movimiento hacia arriba del cohete
float rocketMoveUp = 0.0f;  

// Variable para controlar la velocidad de subida
float incrementoSubida = 100.0f; 

int modo = GL_FILL;

std::chrono::steady_clock::time_point lastTime;  // Variable para guardar el tiempo anterior

// Variable para almacenar el tiempo transcurrido

float deltaTime = 0.0f;  


void initTimer() {
    lastTime = std::chrono::steady_clock::now();
}







void setModo(int M) {
    modo = M;  // Cambia el modo de dibujo
    glPolygonMode(GL_FRONT_AND_BACK, modo);  // Aplica el nuevo modo a los polígonos
}








class Ejes:Objeto3D 
{ 
public: 
    float longitud = 30;
// Dibuja el objeto
void draw( )
{
  glDisable (GL_LIGHTING);
  glBegin (GL_LINES);
  {
    glColor3f (0, 1, 0);
    glVertex3f (0, 0, 0);
    glVertex3f (0, longitud, 0);

    glColor3f (1, 0, 0);
    glVertex3f (0, 0, 0);
    glVertex3f (longitud, 0, 0);

    glColor3f (0, 0, 1);
    glVertex3f (0, 0, 0);
    glVertex3f (0, 0, longitud);
  }
  glEnd ();
  glEnable (GL_LIGHTING);

}
} ; 

Ejes ejesCoordenadas;


//-------------------------------------P4 TEXTURAS---------------------------

bool Objeto3D::asignarTextura(const char* archivo_nombre){
  unsigned ancho, alto;
  
  unsigned char* imagen = LeerArchivoJPEG(archivo_nombre, ancho, alto);
  
  if(!imagen){
    cerr << " Error al leer la imagen:" << archivo_nombre<< std::endl;
    return false;
  }
  
  glGenTextures(1, &texturaID);
  glBindTexture(GL_TEXTURE_2D, texturaID);
  
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);  
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, imagen);
  
  delete[] imagen;
  

  return true;
}

    
    
    
void Objeto3D::activarTextura(){
  
  	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturaID);
  
  
}

//---------------------------------P2 MALLA --------------------------------

void setdrawNormales(){
    
    if(pintarNormales)
    pintarNormales=false;
    else
    pintarNormales=true;
    
    

}


class MallaTriangulos : public Objeto3D {
private:
    vector<Vector3> vertices;
    vector<vector<int>> caras;  // Cada cara es una lista de 3 índices a los vértices
    vector<Vector3> normales_caras;
    vector<Vector3> normales_vertices;
    vector<pair<float, float>> coordsTextura; // Coordenadas de textura
    
public:

    // Constructor
    
    MallaTriangulos(){}
    
    void empty(const char *nombre_archivo) {

        // Vectores temporales para almacenar los datos del archivo PLY
        vector<float> vertices_ply;
        vector<int> caras_ply;

        // Leer el archivo PLY
        ply::read(nombre_archivo, vertices_ply, caras_ply);

        
        for (size_t i = 0; i < vertices_ply.size(); i += 3) {
            float x = vertices_ply[i];
            float y = vertices_ply[i + 1];
            float z = vertices_ply[i + 2];
            vertices.push_back(Vector3(x, y, z));
        }

        
        for (size_t i = 0; i < caras_ply.size(); i += 3) {
            vector<int> cara = {caras_ply[i], caras_ply[i + 1], caras_ply[i + 2]};
            caras.push_back(cara);
        }

        
        calcularNormalesCaras();
        calcularNormalesVertices();
    }
    
    //Utilizo la tecnica de mapeo con proyeccion frontal
    
    void calcularCoordenadasTexturaConBoundingBox() {
        coordsTextura.clear(); // Limpiar las coordenadas anteriores

        // Inicializar los extremos de la caja envolvente
        Vector3 minVertice = vertices[0];
        Vector3 maxVertice = vertices[0];

        // Determinar los límites de la caja envolvente
        for (const auto& vertice : vertices) {
            if (vertice.x < minVertice.x) minVertice.x = vertice.x;
            if (vertice.y < minVertice.y) minVertice.y = vertice.y;
            if (vertice.z < minVertice.z) minVertice.z = vertice.z;

            if (vertice.x > maxVertice.x) maxVertice.x = vertice.x;
            if (vertice.y > maxVertice.y) maxVertice.y = vertice.y;
            if (vertice.z > maxVertice.z) maxVertice.z = vertice.z;
        }

        // Calculo el rango de la caja envolvente
        Vector3 rango = maxVertice - minVertice;

        // Calculo las coordenadas de textura para cada vértice basado en la caja envolvente
        for (const auto& vertice : vertices) {
            float u = (vertice.x - minVertice.x) / rango.x; // Escalado en X
            float v = (vertice.y - minVertice.y) / rango.y; // Escalado en Y
            coordsTextura.push_back(make_pair(u, v));
        }
    }

    
    
    
    void draw() {
        glEnable(GL_TEXTURE_2D); // Asegúro de que las texturas estén habilitadas
        for (const auto& cara : caras) {
            glBegin(GL_TRIANGLES);
            for (int i = 0; i < 3; ++i) {
                glTexCoord2f(coordsTextura[cara[i]].first, coordsTextura[cara[i]].second);
                glVertex3f(vertices[cara[i]].x, vertices[cara[i]].y, vertices[cara[i]].z);
            }
            glEnd();
        }
        glDisable(GL_TEXTURE_2D); // Desactivo la textura después de dibujar
    }



    // Calcular normales de las caras
    void calcularNormalesCaras() {
        normales_caras.clear();
        for (const auto& cara : caras) {

            const Vector3& v0 = vertices[cara[0]];
            const Vector3& v1 = vertices[cara[1]];
            const Vector3& v2 = vertices[cara[2]];

            // Calcular los vectores de los lados del triángulo
            Vector3 vector1 = v1 - v0;
            Vector3 vector2 = v2 - v0;

            // Calcular el producto cruzado para obtener la normal
            Vector3 normal = Vector3::producvec(vector1, vector2);

            // Normalizar 
            normal.normalizacion();

            normales_caras.push_back(normal);
        }
    }

    // Calcular normales de los vértices como el promedio de las normales de las caras adyacentes

    void calcularNormalesVertices() {
        normales_vertices.assign(vertices.size(), Vector3(0, 0, 0));

        for (size_t i = 0; i < caras.size(); ++i) {

            const auto& cara = caras[i];
            const Vector3& normal_cara = normales_caras[i];

            normales_vertices[cara[0]] += normal_cara;
            normales_vertices[cara[1]] += normal_cara;
            normales_vertices[cara[2]] += normal_cara;
        }

        // Normalizar todas las normales de los vértices
        for (auto& normal_vertice : normales_vertices) {
            normal_vertice.normalizacion();
        }
    }
    
    
    
    
    
    
    void dibujarMallaSombreadoPlano() {

        // Configurar el modelo de sombreado a plano
        glShadeModel(GL_FLAT);
        
        calcularNormalesCaras();

        
        for (int i = 0; i < normales_caras.size() ; i++) {

            glBegin(GL_TRIANGLES); 

            
            // Normal de la cara (nx, ny, nz) 
            float nx = normales_caras[i].x;
            float ny = normales_caras[i].y;
            float nz = normales_caras[i].z;

            // Asignar la normal de la cara antes del último vértice
            // Dibujo de los vértices de la cara, con la normal antes del último vértice
            glVertex3f(vertices[caras[i][0]].x, vertices[caras[i][0]].y, vertices[caras[i][0]].z); // Vértice 1
            glVertex3f(vertices[caras[i][1]].x, vertices[caras[i][1]].y, vertices[caras[i][1]].z); // Vértice 2

            // Asignar la normal de la cara antes de enviar el último vértice
            glNormal3f(nx, ny, nz);
            glVertex3f(vertices[caras[i][2]].x, vertices[caras[i][2]].y, vertices[caras[i][2]].z); // Vértice 3

            glEnd();
        }
    }

    

    void dibujarMallaSombreadoSuave() {
        
        
        calcularNormalesCaras();
        calcularNormalesVertices();
        
        glShadeModel(GL_SMOOTH);

        
        for (int i = 0; i < normales_caras.size(); i++) {
            glBegin(GL_TRIANGLES); 

            // Dibujo de los vértices de la cara, asignando la normal de cada vértice
            glNormal3f(normales_vertices[caras[i][0]].x, normales_vertices[caras[i][0]].y, normales_vertices[caras[i][0]].z);
            glVertex3f(vertices[caras[i][0]].x, vertices[caras[i][0]].y, vertices[caras[i][0]].z); // Vértice 1

            glNormal3f(normales_vertices[caras[i][1]].x, normales_vertices[caras[i][1]].y, normales_vertices[caras[i][1]].z);
            glVertex3f(vertices[caras[i][1]].x, vertices[caras[i][1]].y, vertices[caras[i][1]].z); // Vértice 2

            glNormal3f(normales_vertices[caras[i][2]].x, normales_vertices[caras[i][2]].y, normales_vertices[caras[i][2]].z);
            glVertex3f(vertices[caras[i][2]].x, vertices[caras[i][2]].y, vertices[caras[i][2]].z); // Vértice 3

            glEnd();
        }
    }

    void dibujarNormalesCaras(float color[3]) {
        
        glDisable(GL_LIGHTING);
        
        glColor3f(color[0], color[1], color[2]);  // Establece el color para las normales

        glBegin(GL_LINES);
        
        for (size_t i = 0; i < caras.size(); i++) {
            // Obtener los índices de los vértices del triángulo
            const vector<int> &cara = caras[i];
            const Vector3 &v0 = vertices[cara[0]];
            const Vector3 &v1 = vertices[cara[1]];
            const Vector3 &v2 = vertices[cara[2]];

            // Calcular el centro del triángulo
            Vector3 centro;
            centro.x = (v0.x + v1.x + v2.x) / 3.0f;
            centro.y = (v0.y + v1.y + v2.y) / 3.0f;
            centro.z = (v0.z + v1.z + v2.z) / 3.0f;

            // Obtener la normal de la cara
            const Vector3 &normal = normales_caras[i];

            // Dibujar la línea desde el centro de la cara en la dirección de la normal
            glVertex3f(centro.x, centro.y, centro.z);  // Punto inicial (centro de la cara)
            glVertex3f(centro.x + normal.x * 0.5f,     
                    centro.y + normal.y * 0.5f,
                    centro.z + normal.z * 0.5f);    // Punto final (en la dirección de la normal)
        }
        
        glEnd();
        
        glEnable(GL_LIGHTING);
    }
    
};


//------------------------------CLASE MATERIAL------------------------

class Material {
public:
    
    GLfloat ambiente[4];    // ambiente
    GLfloat difusa[4];      // difuso
    GLfloat especular[4];   // especular
    GLfloat brillo;         // Brillo del material 

    // Constructor por defecto (material estándar)
    Material() {

    // Inicializar colores ambiente, difuso y especular con valores por defecto
        GLfloat ambienteDefault[4] = {0.2f, 0.2f, 0.2f, 1.0f};
        GLfloat difusaDefault[4] = {0.8f, 0.8f, 0.8f, 1.0f};
        GLfloat especularDefault[4] = {1.0f, 1.0f, 1.0f, 1.0f};

        for (int i = 0; i < 4; i++) {
            ambiente[i] = ambienteDefault[i];
            difusa[i] = difusaDefault[i];
            especular[i] = especularDefault[i];
        }

        // Inicializar brillo
        brillo = 50.0f;
}


    // Constructor con parámetros
    Material(GLfloat amb[4], GLfloat dif[4], GLfloat esp[4], GLfloat brillo) {
        for (int i = 0; i < 4; i++) {
            ambiente[i] = amb[i];
            difusa[i] = dif[i];
            especular[i] = esp[i];
        }
        this->brillo = brillo;
    }

    // Constructor de asignación utilizando un bucle
    Material(const Material& otro) {
        for (int i = 0; i < 4; i++) {
            ambiente[i] = otro.ambiente[i];
            difusa[i] = otro.difusa[i];
            especular[i] = otro.especular[i];
        }
        brillo = otro.brillo;
    }

    // Método para aplicar el material
    void aplicar() {
        glMaterialfv(GL_FRONT, GL_AMBIENT, ambiente);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, difusa);
        glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
        glMaterialf(GL_FRONT, GL_SHININESS, brillo);
    }
};








    
    


//___________________________________________PFINAL_______________________________________



    Esfera::Esfera(float radio, int slices, int stacks) {
            // Generar vértices y coordenadas de textura
            for (int i = 0; i <= stacks; ++i) {
                float lat = M_PI * float(i) / float(stacks); // Latitud
                for (int j = 0; j <= slices; ++j) {
                    float lon = 2 * M_PI * float(j) / float(slices); // Longitud
                    
                    // Coordenadas esféricas convertidas a cartesianas
                    float z = radio * sin(lat) * cos(lon);
                    float y = radio * cos(lat);
                    float x = radio * sin(lat) * sin(lon);
                    
                    // Almacenar vértices
                    vertices.push_back(Vector3(x, y, z));
                    
                    // Coordenadas de textura
                    texCoords.push_back(std::make_pair(float(j) / slices, float(i) / stacks));
                }
            }

            // Generar caras
            for (int i = 0; i < stacks; ++i) {
                for (int j = 0; j < slices; ++j) {
                    int first = i * (slices + 1) + j; //indice del primer vertice en cada nivel
                    int second = first + slices + 1; //indice el vertince adyacente al primero

                    // Dos triángulos por cara
                    caras.push_back(first);   // Primer vértice del primer triángulo
                    caras.push_back(second);  // Primer vértice del segundo triángulo
                    caras.push_back(first + 1); // Segundo vértice del primer triángulo

                    caras.push_back(second);  // Primer vértice del segundo triángulo
                    caras.push_back(second + 1); // Segundo vértice del segundo triángulo
                    caras.push_back(first + 1); // Segundo vértice del primer triángulo
                }
            }
        }



        void Esfera::draw() {

            
            
            glBegin(GL_TRIANGLES);  // Inicia el bloque de triángulos

            // Iterar sobre las caras de la esfera
            for (size_t i = 0; i < caras.size(); i += 3) {
                
                for (int j = 0; j < 3; ++j) {
                    
                    glTexCoord2f(texCoords[caras[i + j]].first, texCoords[caras[i + j]].second);
                    glVertex3f(vertices[caras[i + j]].x, vertices[caras[i + j]].y, vertices[caras[i + j]].z);
                }
            }

            glEnd();  // Finaliza el bloque de triángulos

            

        }


    

    Planeta::Planeta(float radioEsfera, float radioOrbital, int slices, int stacks, float velocidadOrbit, float velocidadRot)
        : esfera(radioEsfera, slices, stacks), radioOrbital(radioOrbital), segmentosxz(slices), 
        velocidadOrbitario(velocidadOrbit), velocidadRotacion(velocidadRot), anguloOrbitario(0.0f), 
        anguloRotacion(0.0f), tiempoInicio(std::chrono::steady_clock::now()) {}  





    // Método para dibujar la órbita
    void Planeta::drawOrbita(float r, int num_segments) {

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < num_segments; i++) {
            float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);  // Ángulo en radianes
            float x = r * cosf(theta);  
            float z = r * sinf(theta);  
            glVertex3f(x , 0.0f, z);  
        }
        glEnd();

    }

    // Método para mover el planeta en función del tiempo
    void Planeta::mover() {

        auto tiempoActual = std::chrono::steady_clock::now();

        
        std::chrono::duration<float> deltaTiempo = tiempoActual - tiempoInicio; 
        tiempoInicio = tiempoActual;

        // Actualiza el ángulo orbital 
        anguloOrbitario += velocidadOrbitario * deltaTiempo.count();  
        if (anguloOrbitario >= 360.0f) {
            anguloOrbitario -= 360.0f;  // Asegura que el ángulo no supere 360°
        }

        
    }

    // Método para rotar el planeta sobre su propio eje
    void Planeta::rotarSobreEje() {

        auto tiempoActual = std::chrono::steady_clock::now();
        std::chrono::duration<float> deltaTiempo = tiempoActual - tiempoInicio;
        
        anguloRotacion += velocidadRotacion * deltaTiempo.count(); 

        
        if (anguloRotacion >= 360.0f) {
            anguloRotacion -= 360.0f;
        }

        
    }


    // Método para dibujar el planeta con la animación de su órbita y rotación
    void Planeta::draw() {

        glPushMatrix();

        // Dibujar la órbita
        this->drawOrbita(radioOrbital, segmentosxz);

        // Mover el planeta a su posición en la órbita
        float x = radioOrbital * cosf(anguloOrbitario * 3.1415926f / 180.0f);
        float z = radioOrbital * sinf(anguloOrbitario * 3.1415926f / 180.0f);
        glTranslatef(x, 0.0f, z);  // Traslación para situar el planeta en su órbita

        // Rotación sobre su propio eje
        glRotatef(anguloRotacion, 0.0f, 1.0f, 0.0f);  // Rotación alrededor del eje Y
        

        // Dibujar el planeta (esfera)
        esfera.draw();

        glPopMatrix();
    }



    // Método para aumentar la velocidad orbital de acuerdo a un factor
    void Planeta::aumentarVelocidadOrbital(float factor) {
        // Aumenta la velocidad orbital sumando por el factor
        velocidadOrbitario += factor;

        // Asegura que la velocidad orbital no sea negativa 
        if (velocidadOrbitario < 0.0f) {
            velocidadOrbitario = 0.0f;
        }
    }





Esfera sol(10.0f, 100, 100); // Sol con un radio de 10.0


float distancia = 15.0f;
Planeta mercurio(3.0f, distancia + 5.0f, 50, 50, 1.0f, 12000.0f);   // Mercurio
Planeta venus(6.0f, distancia * 2.5f, 50, 50, 1.0f, 12000.0f);     // Venus
Planeta tierra(6.4f, distancia * 4.0f, 50, 50, 1.0f, 12000.0f);     // Tierra
Planeta marte(6.7f, distancia * 5.5f, 50, 50, 1.0f, 12000.0f);    // Marte
Planeta jupiter(8.0f, distancia * 7.5f, 50, 50, 1.0f, 12000.0f);  // Júpiter
Planeta saturno(7.5f, distancia * 9.5f, 50, 50, 1.0f, 12000.0f); // Saturno
Planeta urano(6.3f, distancia * 11.5f, 50, 50, 1.0f, 12000.0f);  // Urano
Planeta neptuno(6.1f, distancia * 13.5f, 50, 50, 1.0f, 12000.0f); // Neptuno


MallaTriangulos tstory;
MallaTriangulos rocket;

//MATERIALES UTILIZADOS 


// Material Azul Turquesa
GLfloat azulTurquesaAmbiente[] = { 0.1f, 0.2f, 0.2f, 1.0f };
GLfloat azulTurquesaDifuso[] = { 0.3f, 0.8f, 0.8f, 1.0f };
GLfloat azulTurquesaEspecular[] = { 0.5f, 1.0f, 1.0f, 1.0f };
GLfloat brilloAzulTurquesa = 50.0f;
Material materialAzulTurquesa(azulTurquesaAmbiente, azulTurquesaDifuso, azulTurquesaEspecular, brilloAzulTurquesa);

// Material Rosa Claro
GLfloat rosaClaroAmbiente[] = { 0.4f, 0.2f, 0.3f, 1.0f };
GLfloat rosaClaroDifuso[] = { 0.8f, 0.5f, 0.6f, 1.0f };
GLfloat rosaClaroEspecular[] = { 1.0f, 0.7f, 0.8f, 1.0f };
GLfloat brilloRosaClaro = 60.0f;
Material materialRosaClaro(rosaClaroAmbiente, rosaClaroDifuso, rosaClaroEspecular, brilloRosaClaro);

// Material Esmeralda
GLfloat esmeraldaAmbiente[] = { 0.0215, 0.1745, 0.0215, 0.55 };
GLfloat esmeraldaDifuso[] = { 0.07568, 0.61424, 0.07568, 0.55 };
GLfloat esmeraldaEspecular[] = { 0.633, 0.727811, 0.633, 0.55 };
GLfloat brilloEsmeralda = 76.8f;
Material materialEsmeralda(esmeraldaAmbiente, esmeraldaDifuso, esmeraldaEspecular, brilloEsmeralda);

// Material Rubí
GLfloat rubiAmbiente[] = { 0.1745, 0.01175, 0.01175, 0.55 };
GLfloat rubiDifuso[] = { 0.61424, 0.04136, 0.04136, 0.55 };
GLfloat rubiEspecular[] = { 0.727811, 0.626959, 0.626959, 0.55 };
GLfloat brilloRubi = 76.8f;
Material materialRubi(rubiAmbiente, rubiDifuso, rubiEspecular, brilloRubi);

    


// Función de actualización para animación
void update(int value) {
   

    if (modoAnimacion) {
        // Actualiza la rotación y el movimiento orbital de cada planeta
        mercurio.mover();
        mercurio.rotarSobreEje();
        venus.mover();
        venus.rotarSobreEje();
        tierra.mover();
        tierra.rotarSobreEje();
        marte.mover();
        marte.rotarSobreEje();
        jupiter.mover();
        jupiter.rotarSobreEje();
        saturno.mover();
        saturno.rotarSobreEje();
        urano.mover();
        urano.rotarSobreEje();
        neptuno.mover();
        neptuno.rotarSobreEje();

        glutPostRedisplay();  // Redibuja la escena
    }

    glutTimerFunc(1/60.0, update, 0);  // Llamada a update() cada 1/60 ms 
}


void configurarLuces() {
    // Activa la iluminación
    glEnable(GL_LIGHTING);

    // Configura la luz 0 como luz blanca
    GLfloat luzBlancaDifusa[] = {1.0f, 1.0f, 1.0f, 1.0f};  // Luz blanca difusa
    GLfloat luzBlancaEspecular[] = {1.0f, 1.0f, 1.0f, 1.0f};  // Componente especular blanca
    GLfloat luzBlancaAmbiente[] = {0.5f, 0.5f, 0.5f, 1.0f};  // Componente ambiente tenue

    GLfloat posicionLuz0[] = {100.0f, 200.0f, 10.0f, 1.0f};  // Posición de la luz 0

    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzBlancaDifusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzBlancaEspecular);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luzBlancaAmbiente);
    glLightfv(GL_LIGHT0, GL_POSITION, posicionLuz0);

    // Activa la luz 0
    glEnable(GL_LIGHT0);

 }




void initModel (){

    
    //Asignamos texturas a los planetas y el sol

    sol.asignarTextura("sol.jpg");
    mercurio.asignarTextura("mercurio.jpg");
    venus.asignarTextura("venus.jpg");
    tierra.asignarTextura("tierra.jpg");
    marte.asignarTextura("marte.jpg");
    jupiter.asignarTextura("jupiter.jpg");
    saturno.asignarTextura("saturno.jpg");
    urano.asignarTextura("urano.jpg");
    neptuno.asignarTextura("neptuno.jpg");

    //Asiganamos texturas a nuestras mallas
    
    rocket.empty("rocket.ply");
    tstory.empty("toy_story.ply");

}



void ColorSeleccion(int i, int componente) 
 { 
  
    unsigned char r = (i & 0xFF); 
    unsigned char g = (componente & 0xFF); 
    glColor3ub(r, g, 0); 
    
  
 }



/**	void DibujaEscena( bool seleccion )

Procedimiento de dibujo del modelo. Es llamado por glut cada vez que se debe redibujar.

**/

void dibujoEscena (bool seleccion)
{
  static GLfloat  pos[4] = { 5.0, 5.0, 10.0, 0.0 };	// Posicion de la fuente de luz
  float colorv[3] = {1.0f, 1.0f, 1.0f};

  float  color[4] = { 1.0, 1.0, 1, 1 };

  glPushMatrix ();		

  glClearColor (0.0, 0.0, 0.0, 1.0);	// Fija el color de fondo a negro

  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Inicializa el buffer de color y el Z-Buffer

  transformacionVisualizacion ();	

  configurarLuces();

  
  // Dibujar el Sol

  if (seleccion) {
        glDisable(GL_TEXTURE_2D);  // Desactiva las texturas
        glDisable(GL_DITHER);  // Desactiva el dithering
        glDisable(GL_LIGHTING);  // Desactiva la iluminación
    } else {
        glEnable(GL_TEXTURE_2D);  // Activa las texturas
        glEnable(GL_LIGHTING);  // Activa la iluminación
    }


    glPushMatrix ();
    
    glTranslatef(0.0f, 0.0f, 0.0f);


    
 
 
    sol.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    sol.draw();
    glDisable(GL_TEXTURE_2D); 

    glPopMatrix ();

    glPushMatrix();

    // Dibujar los planetas
    mercurio.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    mercurio.draw();
    glDisable(GL_TEXTURE_2D);

    venus.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    venus.draw();
    glDisable(GL_TEXTURE_2D);

    tierra.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    tierra.draw();
    glDisable(GL_TEXTURE_2D);

    marte.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    marte.draw();
    glDisable(GL_TEXTURE_2D);

    jupiter.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    jupiter.draw();
    glDisable(GL_TEXTURE_2D);

    saturno.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    saturno.draw();
    glDisable(GL_TEXTURE_2D);

    urano.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    urano.draw();
    glDisable(GL_TEXTURE_2D);

    neptuno.activarTextura();
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color); 
    neptuno.draw();
    glDisable(GL_TEXTURE_2D);


    glPopMatrix();

    
    
    glPushMatrix();

    
    glTranslatef(50.0f, 50.0f, 50.0f);  // Posición toy story
    glRotatef(-90, 1.0f, 0.0f, 0.0f);  
    

    
    if (!seleccion) {
        materialRubi.aplicar();
        tstory.dibujarMallaSombreadoSuave();  

        if(pintarNormales){

            tstory.dibujarNormalesCaras(colorv);

        }

    } else {
        ColorSeleccion(1, 0);  // Color único para la selección 

        tstory.dibujarMallaSombreadoSuave(); 

        if(pintarNormales){

            tstory.dibujarNormalesCaras(colorv);

        }
    }

    

    glPopMatrix ();



    glPushMatrix();
    glTranslatef(-50.0f, 50.0f + rocketMoveUp, -50.0f);  // Posición del cohete, con movimiento hacia arriba
    glRotatef(-90, 1.0f, 0.0f, 0.0f);

    
    if (!seleccion) {
        materialAzulTurquesa.aplicar();
        rocket.dibujarMallaSombreadoSuave();  

        if(pintarNormales){

            rocket.dibujarNormalesCaras(colorv);

        }
        
    } else {
        ColorSeleccion(2, 0);  // Color único para la selección
        rocket.dibujarMallaSombreadoSuave();  

        if(pintarNormales){

            rocket.dibujarNormalesCaras(colorv);

        }
        
    }

    glPopMatrix();  
     

    glPopMatrix ();		

}





// Función para actualizar el color del objeto seleccionado
void actualizarColorSeleccionado(int i, int componente) {

    if (i == 1) {

        materialRubi=materialEsmeralda;  
            
    } else if (i == 2) {

        materialAzulTurquesa=materialRosaClaro;  
        // Incrementa el valor de rocketMoveUp para simular el movimiento hacia arriba
        rocketMoveUp += incrementoSubida;  // Mueve el cohete hacia arriba gradualmente

    }
    
    
}







void Dibuja (void)
{
  
  dibujoEscena(false); 
  glutSwapBuffers();
  
}




int pick(int x, int y, int *i) {
    GLint viewport[4];
    unsigned char data[4];

    // Obtiene el tamaño del viewport
    glGetIntegerv(GL_VIEWPORT, viewport);

    // Deshabilita efectos para lectura precisa de píxeles
    glDisable(GL_DITHER);
    glDisable(GL_LIGHTING);

    // Dibuja la escena para la selección de píxeles
    dibujoEscena(true);

    // Restaura las configuraciones originales
    glEnable(GL_LIGHTING);
    glEnable(GL_DITHER);

    // Asegura que el buffer se haya completado
    glFlush();
    glFinish();

    // Lee el píxel en la posición especificada
    glReadPixels(x, viewport[3] - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);

    // Asigna los valores leídos
    *i = data[0];
    

    // Imprime información del píxel seleccionado
    cout << "Pixel seleccionado en (" << x << ", " << y << "): "
              << "R=" << static_cast<int>(data[0]) << " "
              << "G=" << static_cast<int>(data[1]) << " "
              << "B=" << static_cast<int>(data[2]) << " "
              << "A=" << static_cast<int>(data[3]) << std::endl;

    // Redibuja la escena después de seleccionar
    glutPostRedisplay();

    return *i;
}





/**	void idle()

Procedimiento de fondo. Es llamado por glut cuando no hay eventos pendientes.

**/
void idle (int v)
{

  glutPostRedisplay ();		// Redibuja
  glutTimerFunc (30, idle, 0);	// Vuelve a activarse dentro de 30 ms
}
