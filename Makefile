##############################################################
#  Practicas de Informática Gráfica. Curso 2022/2023.
#  Makefile de ejemplo para la construccion de las practicas.
##############################################################

# EJECUTABLE=  nombre del fichero ejecutable que queremos crear
EJECUTABLE=  practicasIG

#  MODULOS=  lista de nombres con los modulos que se van a 
#            compilar. Cada uno se corresponde con un fichero C
#            Se le pone la extension .o para indicar el fichero objeto
#            generado por el compilador.
MODULOS=  $(EJECUTABLE).o entradaTeclado.o visual.o mouse.o modelo.o file_ply_stl.o lector-jpg.o

#  INCLUDEDIRS= Lista de caminos a los directorios donde se encuentran
#               ficheros include. Si se cambia de instalación es posible
#               que se deban modificar. 
INCLUDEDIR= /usr/X11R6/include 

#  LIBSDIRS=  Lista de caminos a los directorios donde se encuentran
#              las librerías. Si se cambia de instalación es posible
#              que se deban modificar. Ver lista de librerías más abajo
LIBSDIR= /usr/X11R6/lib 

################ NO MODIFICAR A PARTIR DE AQUI ########################

#  CFLAGS= Parametros para el compilador de C
#        
#          -g   (para que genere información para el depurador)
#          -c   (solo compilar cada modulo, no linkar)
#          -I   (indicamos directorios donde buscar los include)
CFLAGS=  -g -c -DXWINDOWS  -I$(INCLUDEDIR) 

#  LDFLAGS= Parametros del linkador. (ld)
#           le decimos que busque las librerías 
#           de X WINDOWS en el directorio indicado         
LDFLAGS=   -L$(LIBSDIR) 

#  LIBS= librerías que vamos a linkar para hacer nuestro programa
LIBS=    -lglut -lGLU -lGL -lX11 -lXext -lc -lm -ljpeg

#  CC= orden de UNIX que invoca al compilador de C
#      (en este caso "gcc" llama al compilador de C/C++ de GNU) 
CC=        g++

#   Las siguientes líneas le indican al programa make que
#   para construir el ejecutable debe compilar primero los 
#   ficheros objeto que aun no estén compilados y después linkarlos 
#   todos juntos.
$(EJECUTABLE): $(MODULOS)	
	$(CC) -o $(EJECUTABLE) $(LDFLAGS) $(MODULOS) $(LIBS)   

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Regla para compilar lector-jpg.cpp
lector-jpg.o: lector-jpg.cpp lector-jpg.h
	$(CC) $(CFLAGS) lector-jpg.cpp -o lector-jpg.o

# Objetivo 'clean' para eliminar archivos objeto y el ejecutable
clean:
	rm -f $(MODULOS) $(EJECUTABLE)
