*Este proyecto ha sido creado como parte del currículo de 42 por <font color="skyblue">**maricamp**</font>*

<font color="orange">**Descripción**</font>\
Get Next Line es una función en C cuyo objetivo es leer una línea completa desde un file descriptor, independientemente de su tamaño o de cuántas veces sea necesario llamar al sistema operativo para obtenerla.

<font color="orange">**Instrucciones**</font>\
    - Llamar a la función get_next_line de manera repetida permitirá leer el contenido del descriptor de archivo línea a línea.\
    - La función debe devolver la línea recientemente leída.\
    - Si no hay más contenido o si ocurre un error, debe devolver NULL.\
    - Cada línea devuelta debe terminar con \n, excepto si se alcanza el final del archivo y éste no termina con un \n.\
    - La memoria de la línea devuelta debe liberarse después de usarla para evitar fugas.\
    - La función debe comportarse correctamente con archivos y con stdin.\
    - En get_next_line.h se debe incluir al menos el prototipo de la función get_next_line.\
    - Se pueden añadir todas las funciones de ayuda necesarias en get_next_line_utils.c.\
<font color="orange">**Recursos**</font>\
Funciones de lectura (read)

Manejo de memoria dinámica (malloc, free)

Funciones de manejo de cadenas (ft_strlen, ft_strchr, memcpy si se desea)

<font color="orange">Casos de uso</font>

Leer un archivo línea a línea:
``````
int fd = open("archivo.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
``````

Leer desde stdin:
``````
char *line;
while ((line = get_next_line(STDIN_FILENO)) != NULL)
{
    printf("%s", line);
    free(line);
}
``````

Archivos vacíos: get_next_line devuelve NULL inmediatamente.\
Archivos con líneas muy largas: la función debe manejar cualquier tamaño de línea sin errores ni timeout.

