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
modulo entradaTeclado.c
	Gestion de eventos de teclado
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>		// Libreria de utilidades de OpenGL
#include "practicasIG.h"
#include "modelo.h"
#include <iostream>

using namespace std;

/** 

Imprime en la consola las instrucciones del programa

**/
void printHelp ()
{

  printf ("\n\n     Prácticas de Informática Gráfica	Curso 2023-2024");
  printf ("\n\n Dpto. Lenguajes y Sistemas Informaticos");
  printf ("\n E.T.S.I. Informatica		Univ. de Granada ");
  printf ("\n");
  printf ("\n Opciones: \n\n");
  printf ("h, H: Imprime informacion de ayuda \n");
  printf ("PgUp, PgDn: avanza y retrocede la cámara \n\n");
  printf ("+,-: avanza y retrocede la cámara \n\n");
  printf ("Teclas de movimiento de cursor: giran la camara\n");
  // Anyade la informacion de las opciones que introduzcas aqui !! 
  
  
  // Controles de animación
  printf("A: Activa o desactiva el modo de animación\n");

  // Controles de velocidad orbital de cada planeta
  printf("M: Aumenta la velocidad orbital de Mercurio\n");
  printf("V: Aumenta la velocidad orbital de Venus\n");

  
  printf("T: Aumenta la velocidad orbital de la Tierra\n");
  printf("X: Aumenta la velocidad orbital de Marte\n");

  
  printf("J: Aumenta la velocidad orbital de Júpiter\n");
  printf("S: Aumenta la velocidad orbital de Saturno\n");
  printf("U: Aumenta la velocidad orbital de Urano\n");
  printf("N: Aumenta la velocidad orbital de Neptuno\n");



  // Modos de visualización
  printf ("P: Cambia al modo de puntos (GL_POINT)\n");
  printf ("L: Cambia al modo de líneas (GL_LINE)\n");
  printf ("F: Cambia al modo de relleno (GL_FILL)\n");
  printf ("D: Dibuja las normales de las caras de las mallas\n");
  
  
  //Informacion para salir      

  printf ("\n Escape: Salir");
  printf ("\n\n\n");
}




/* @teclado ---------------------------------------------------------------- */

/** 		void letra (unsigned char k, int x, int y)

Este procedimiento es llamado por el sistema cuando se pulsa una tecla normal
El codigo k es el ascii de la letra

Para anyadir nuevas ordenes de teclado coloca el correspondiente case.

Parametros de entrada:

k: codigo del caracter pulsado

x:

y:

**/

float rotxCamara = 30, rotyCamara = 45;
float dCamara = 10;


void letra (unsigned char k, int x, int y)
{

  switch (k)
    {
    case 'h':
    case 'H':
      printHelp ();		// H y h imprimen ayuda
      break;
    case '+':			// acerca la cámara
      dCamara -= 5.0;
      break;
    case '-':			// aleja la cámara
      dCamara += 5.0;
      break;

    case 'D':
      setdrawNormales();
      break;
    case 'A':
      modoAnimacion = !modoAnimacion;
      break;
      
    case 'M':  // Rotar Mercurio
    mercurio.aumentarVelocidadOrbital(1.2f);
    break;

    case 'V':  // Rotar Venus
        venus.aumentarVelocidadOrbital(1.2f);
        break;

    case 'T':  // Rotar Tierra
        tierra.aumentarVelocidadOrbital(1.2f);
        break;

    case 'X':  // Rotar Marte
        marte.aumentarVelocidadOrbital(1.2f);
        break;

    case 'J':  // Rotar Júpiter
        jupiter.aumentarVelocidadOrbital(1.2f);
        break;

    case 'S':  // Rotar Saturno
        saturno.aumentarVelocidadOrbital(1.2f);
        break;

    case 'U':  // Rotar Urano
        urano.aumentarVelocidadOrbital(1.2f);
        break;

    case 'N':  // Rotar Neptuno
        neptuno.aumentarVelocidadOrbital(1.2f);
        break;
            
    case 'P':  // Modo GL_POINT (puntos)
            setModo(GL_POINT);
            break;
            
    case 'L':  // Modo GL_LINE (líneas)
	    setModo(GL_LINE);
	    break;
	    
    case 'F':  // Modo GL_FILL (relleno)
	    setModo(GL_FILL);
      break;
            
    case 27:			// Escape  Terminar
      exit (0);
    default:
      return;
    }
  setCamara (rotxCamara, rotyCamara, 0.0, dCamara);
  glutPostRedisplay ();		// Algunas de las opciones cambian paramentros
}





				// de la camara. Es necesario actualziar la imagen

/**		void especial(int k, int x, int y)
Este procedimiento es llamado por el sistema cuando se pulsa una tecla
especial. El codigo k esta definido en glut mediante constantes

Parametros de entrada:

k: codigo del caracter pulsado (definido en glut mediante constantes).

x:

y:

**/
void especial (int k, int x, int y)
{

  switch (k)
    {
    case GLUT_KEY_UP:
      rotxCamara += 5.0;	// Cursor arriba + rotacion x
      if (rotxCamara > 360)
	rotxCamara -= 360;
      break;
    case GLUT_KEY_DOWN:
      rotxCamara -= 5.0;
      if (rotxCamara < 0)
	rotxCamara += 360;
      break;
    case GLUT_KEY_LEFT:
      rotyCamara += 5.0;
      if (rotyCamara > 360)
	rotyCamara -= 360;
      break;
    case GLUT_KEY_RIGHT:
      rotyCamara -= 5.0;
      if (rotyCamara < 0)
	rotyCamara += 360;
      break;
    case GLUT_KEY_PAGE_DOWN:	// acerca la cámara
      dCamara -= 5.0;
      break;
    case GLUT_KEY_PAGE_UP:	// aleja la cámara
      dCamara += 5.0;
      break;
    default:
      return;
    }
  setCamara (rotxCamara, rotyCamara, 0.0, dCamara);
  glutPostRedisplay ();		// Actualiza la imagen (ver proc. letra)
}
