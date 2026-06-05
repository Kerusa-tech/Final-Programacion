#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// ============================================================================
// DEFINICIONES DE CONSTANTES Y ESTRUCTURAS
// ============================================================================

#define MAX_USUARIOS 100
#define MAX_CONTENIDO 500
#define MAX_GENEROS 50
#define MAX_VISUALIZACIONES 5000
#define MAX_STRING 100
#define MAX_SINOPSIS 500
#define ARCHIVO_GENEROS "generos.dat"
#define ARCHIVO_USUARIOS "usuarios.dat"
#define ARCHIVO_CONTENIDO "contenido.dat"
#define ARCHIVO_VISUALIZACIONES "visualizaciones.dat"

// Estructura para Géneros
typedef struct {
    int id;
    char nombre[MAX_STRING];
    int activo;
} Genero;

// Estructura para Usuarios
typedef struct {
    int id;
    char email[MAX_STRING];
    char contrasena[MAX_STRING];
    int rol; // 1 = Administrador, 0 = Usuario Común
    int activo;
} Usuario;

// Estructura para Contenido (Películas y Series)
typedef struct {
    int id;
    char titulo[MAX_STRING];
    int año;
    int id_genero;
    char sinopsis[MAX_SINOPSIS];
    int duracion; // en minutos
    int activo;
} Contenido;

// Estructura para Visualizaciones
typedef struct {
    int id;
    int id_usuario;
    int id_contenido;
    int dia;
    int mes;
    int año;
    int calificacion; // 1-10
} Visualizacion;

// Variables globales para almacenar datos
Genero generos[MAX_GENEROS];
Usuario usuarios[MAX_USUARIOS];
Contenido contenido[MAX_CONTENIDO];
Visualizacion visualizaciones[MAX_VISUALIZACIONES];

int cant_generos = 0;
int cant_usuarios = 0;
int cant_contenido = 0;
int cant_visualizaciones = 0;

int usuario_logueado_id = -1;
int usuario_logueado_rol = -1;

// ============================================================================
// FUNCIONES AUXILIARES
// ============================================================================

void limpiar_pantalla() {
    system("cls");
}

void pausar() {
    printf("\nPresiona ENTER para continuar...");
    getchar();
}

int validar_email(const char *email) {
    int tiene_arroba = 0;
    int tiene_punto = 0;
    
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') tiene_arroba++;
        if (email[i] == '.') tiene_punto++;
    }
    
    return (tiene_arroba == 1 && tiene_punto >= 1);
}

int email_existe(const char *email) {
    for (int i = 0; i < cant_usuarios; i++) {
        if (strcmp(usuarios[i].email, email) == 0 && usuarios[i].activo) {
            return 1;
        }
    }
    return 0;
}

int titulo_existe(const char *titulo) {
    for (int i = 0; i < cant_contenido; i++) {
        if (strcmp(contenido[i].titulo, titulo) == 0 && contenido[i].activo) {
            return 1;
        }
    }
    return 0;
}

int genero_existe_y_activo(int id_genero) {
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].id == id_genero && generos[i].activo) {
            return 1;
        }
    }
    return 0;
}

int contenido_tiene_visualizaciones(int id_contenido) {
    for (int i = 0; i < cant_visualizaciones; i++) {
        if (visualizaciones[i].id_contenido == id_contenido) {
            return 1;
        }
    }
    return 0;
}

int genero_tiene_contenido(int id_genero) {
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].id_genero == id_genero && contenido[i].activo) {
            return 1;
        }
    }
    return 0;
}

char* obtener_nombre_genero(int id_genero) {
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].id == id_genero) {
            return generos[i].nombre;
        }
    }
    return "Desconocido";
}

// ============================================================================
// FUNCIONES DE GUARDADO Y CARGA DE ARCHIVOS
// ============================================================================

void guardar_generos() {
    FILE *archivo = fopen(ARCHIVO_GENEROS, "wb");
    if (archivo == NULL) {
        printf("Error al guardar generos.\n");
        return;
    }
    fwrite(&cant_generos, sizeof(int), 1, archivo);
    fwrite(generos, sizeof(Genero), cant_generos, archivo);
    fclose(archivo);
}

void cargar_generos() {
    FILE *archivo = fopen(ARCHIVO_GENEROS, "rb");
    if (archivo == NULL) {
        cant_generos = 0;
        return;
    }
    fread(&cant_generos, sizeof(int), 1, archivo);
    fread(generos, sizeof(Genero), cant_generos, archivo);
    fclose(archivo);
}

void guardar_usuarios() {
    FILE *archivo = fopen(ARCHIVO_USUARIOS, "wb");
    if (archivo == NULL) {
        printf("Error al guardar usuarios.\n");
        return;
    }
    fwrite(&cant_usuarios, sizeof(int), 1, archivo);
    fwrite(usuarios, sizeof(Usuario), cant_usuarios, archivo);
    fclose(archivo);
}

void cargar_usuarios() {
    FILE *archivo = fopen(ARCHIVO_USUARIOS, "rb");
    if (archivo == NULL) {
        cant_usuarios = 0;
        return;
    }
    fread(&cant_usuarios, sizeof(int), 1, archivo);
    fread(usuarios, sizeof(Usuario), cant_usuarios, archivo);
    fclose(archivo);
}

void guardar_contenido() {
    FILE *archivo = fopen(ARCHIVO_CONTENIDO, "wb");
    if (archivo == NULL) {
        printf("Error al guardar contenido.\n");
        return;
    }
    fwrite(&cant_contenido, sizeof(int), 1, archivo);
    fwrite(contenido, sizeof(Contenido), cant_contenido, archivo);
    fclose(archivo);
}

void cargar_contenido() {
    FILE *archivo = fopen(ARCHIVO_CONTENIDO, "rb");
    if (archivo == NULL) {
        cant_contenido = 0;
        return;
    }
    fread(&cant_contenido, sizeof(int), 1, archivo);
    fread(contenido, sizeof(Contenido), cant_contenido, archivo);
    fclose(archivo);
}

void guardar_visualizaciones() {
    FILE *archivo = fopen(ARCHIVO_VISUALIZACIONES, "wb");
    if (archivo == NULL) {
        printf("Error al guardar visualizaciones.\n");
        return;
    }
    fwrite(&cant_visualizaciones, sizeof(int), 1, archivo);
    fwrite(visualizaciones, sizeof(Visualizacion), cant_visualizaciones, archivo);
    fclose(archivo);
}

void cargar_visualizaciones() {
    FILE *archivo = fopen(ARCHIVO_VISUALIZACIONES, "rb");
    if (archivo == NULL) {
        cant_visualizaciones = 0;
        return;
    }
    fread(&cant_visualizaciones, sizeof(int), 1, archivo);
    fread(visualizaciones, sizeof(Visualizacion), cant_visualizaciones, archivo);
    fclose(archivo);
}

void cargar_todos_los_datos() {
    cargar_generos();
    cargar_usuarios();
    cargar_contenido();
    cargar_visualizaciones();
}

void guardar_todos_los_datos() {
    guardar_generos();
    guardar_usuarios();
    guardar_contenido();
    guardar_visualizaciones();
}

// ============================================================================
// FUNCIONES DE AUTENTICACIÓN
// ============================================================================

void login() {
    limpiar_pantalla();
    printf("========== LOGIN ==========\n");
    
    char email[MAX_STRING];
    char contrasena[MAX_STRING];
    
    printf("Email: ");
    fgets(email, MAX_STRING, stdin);
    email[strcspn(email, "\n")] = 0;
    
    printf("Contraseña: ");
    fgets(contrasena, MAX_STRING, stdin);
    contrasena[strcspn(contrasena, "\n")] = 0;
    
    for (int i = 0; i < cant_usuarios; i++) {
        if (strcmp(usuarios[i].email, email) == 0 && 
            strcmp(usuarios[i].contrasena, contrasena) == 0 && 
            usuarios[i].activo) {
            usuario_logueado_id = usuarios[i].id;
            usuario_logueado_rol = usuarios[i].rol;
            printf("\n¡Login exitoso! Bienvenido.\n");
            pausar();
            return;
        }
    }
    
    printf("\nEmail o contraseña incorrectos.\n");
    pausar();
}

void registrarse() {
    limpiar_pantalla();
    printf("========== REGISTRO DE NUEVO USUARIO ==========\n");
    
    if (cant_usuarios >= MAX_USUARIOS) {
        printf("No hay espacio para más usuarios.\n");
        pausar();
        return;
    }
    
    char email[MAX_STRING];
    char contrasena[MAX_STRING];
    
    printf("Email: ");
    fgets(email, MAX_STRING, stdin);
    email[strcspn(email, "\n")] = 0;
    
    if (!validar_email(email)) {
        printf("Email inválido.\n");
        pausar();
        return;
    }
    
    if (email_existe(email)) {
        printf("El email ya está registrado.\n");
        pausar();
        return;
    }
    
    printf("Contraseña: ");
    fgets(contrasena, MAX_STRING, stdin);
    contrasena[strcspn(contrasena, "\n")] = 0;
    
    if (strlen(contrasena) < 4) {
        printf("La contraseña debe tener al menos 4 caracteres.\n");
        pausar();
        return;
    }
    
    usuarios[cant_usuarios].id = cant_usuarios + 1;
    strcpy(usuarios[cant_usuarios].email, email);
    strcpy(usuarios[cant_usuarios].contrasena, contrasena);
    usuarios[cant_usuarios].rol = 0; // Usuario común
    usuarios[cant_usuarios].activo = 1;
    
    cant_usuarios++;
    guardar_usuarios();
    
    printf("\n¡Registro exitoso! Ya puedes iniciar sesión.\n");
    pausar();
}

// ============================================================================
// FUNCIONES DE ADMINISTRADOR - GÉNEROS
// ============================================================================

void agregar_genero() {
    limpiar_pantalla();
    printf("========== AGREGAR GÉNERO ==========\n");
    
    if (cant_generos >= MAX_GENEROS) {
        printf("No hay espacio para más géneros.\n");
        pausar();
        return;
    }
    
    char nombre[MAX_STRING];
    printf("Nombre del género: ");
    fgets(nombre, MAX_STRING, stdin);
    nombre[strcspn(nombre, "\n")] = 0;
    
    for (int i = 0; i < cant_generos; i++) {
        if (strcmp(generos[i].nombre, nombre) == 0 && generos[i].activo) {
            printf("Este género ya existe.\n");
            pausar();
            return;
        }
    }
    
    generos[cant_generos].id = cant_generos + 1;
    strcpy(generos[cant_generos].nombre, nombre);
    generos[cant_generos].activo = 1;
    
    cant_generos++;
    guardar_generos();
    printf("¡Género agregado exitosamente!\n");
    pausar();
}

void listar_generos() {
    limpiar_pantalla();
    printf("========== LISTA DE GÉNEROS ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].activo) {
            printf("ID: %d | Nombre: %s\n", generos[i].id, generos[i].nombre);
            encontrado = 1;
        }
    }
    
    if (!encontrado) {
        printf("No hay géneros registrados.\n");
    }
    pausar();
}

void modificar_genero() {
    limpiar_pantalla();
    printf("========== MODIFICAR GÉNERO ==========\n");
    
    listar_generos();
    
    printf("ID del género a modificar: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].id == id && generos[i].activo) {
            printf("Nuevo nombre: ");
            char nombre[MAX_STRING];
            fgets(nombre, MAX_STRING, stdin);
            nombre[strcspn(nombre, "\n")] = 0;
            
            strcpy(generos[i].nombre, nombre);
            guardar_generos();
            printf("¡Género modificado exitosamente!\n");
            pausar();
            return;
        }
    }
    
    printf("Género no encontrado.\n");
    pausar();
}

void eliminar_genero() {
    limpiar_pantalla();
    printf("========== ELIMINAR GÉNERO ==========\n");
    
    listar_generos();
    
    printf("ID del género a eliminar: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].id == id && generos[i].activo) {
            if (genero_tiene_contenido(id)) {
                printf("No se puede eliminar este género porque tiene contenido asociado.\n");
                pausar();
                return;
            }
            generos[i].activo = 0;
            guardar_generos();
            printf("¡Género eliminado exitosamente!\n");
            pausar();
            return;
        }
    }
    
    printf("Género no encontrado.\n");
    pausar();
}

void menu_generos() {
    while (1) {
        limpiar_pantalla();
        printf("========== GESTIÓN DE GÉNEROS ==========\n\n");
        printf("1. Agregar Género\n");
        printf("2. Listar Géneros\n");
        printf("3. Modificar Género\n");
        printf("4. Eliminar Género\n");
        printf("5. Volver\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                agregar_genero();
                break;
            case 2:
                listar_generos();
                break;
            case 3:
                modificar_genero();
                break;
            case 4:
                eliminar_genero();
                break;
            case 5:
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// FUNCIONES DE ADMINISTRADOR - CONTENIDO
// ============================================================================

void agregar_contenido() {
    limpiar_pantalla();
    printf("========== AGREGAR CONTENIDO ==========\n");
    
    if (cant_contenido >= MAX_CONTENIDO) {
        printf("No hay espacio para más contenido.\n");
        pausar();
        return;
    }
    
    char titulo[MAX_STRING];
    printf("Título: ");
    fgets(titulo, MAX_STRING, stdin);
    titulo[strcspn(titulo, "\n")] = 0;
    
    if (titulo_existe(titulo)) {
        printf("Este título ya existe.\n");
        pausar();
        return;
    }
    
    printf("Año: ");
    int año;
    scanf("%d", &año);
    getchar();
    
    printf("Géneros disponibles:\n");
    listar_generos();
    
    printf("ID del Género: ");
    int id_genero;
    scanf("%d", &id_genero);
    getchar();
    
    if (!genero_existe_y_activo(id_genero)) {
        printf("Género inválido.\n");
        pausar();
        return;
    }
    
    char sinopsis[MAX_SINOPSIS];
    printf("Sinopsis: ");
    fgets(sinopsis, MAX_SINOPSIS, stdin);
    sinopsis[strcspn(sinopsis, "\n")] = 0;
    
    printf("Duración (minutos, 40-300): ");
    int duracion;
    scanf("%d", &duracion);
    getchar();
    
    if (duracion < 40 || duracion > 300) {
        printf("La duración debe estar entre 40 y 300 minutos.\n");
        pausar();
        return;
    }
    
    contenido[cant_contenido].id = cant_contenido + 1;
    strcpy(contenido[cant_contenido].titulo, titulo);
    contenido[cant_contenido].año = año;
    contenido[cant_contenido].id_genero = id_genero;
    strcpy(contenido[cant_contenido].sinopsis, sinopsis);
    contenido[cant_contenido].duracion = duracion;
    contenido[cant_contenido].activo = 1;
    
    cant_contenido++;
    guardar_contenido();
    printf("¡Contenido agregado exitosamente!\n");
    pausar();
}

void listar_contenido() {
    limpiar_pantalla();
    printf("========== LISTA DE CONTENIDO ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].activo) {
            printf("ID: %d | Título: %s | Año: %d | Género: %s | Duración: %d min\n", 
                   contenido[i].id, contenido[i].titulo, contenido[i].año,
                   obtener_nombre_genero(contenido[i].id_genero), contenido[i].duracion);
            printf("Sinopsis: %s\n\n", contenido[i].sinopsis);
            encontrado = 1;
        }
    }
    
    if (!encontrado) {
        printf("No hay contenido registrado.\n");
    }
    pausar();
}

void modificar_contenido() {
    limpiar_pantalla();
    printf("========== MODIFICAR CONTENIDO ==========\n");
    
    listar_contenido();
    
    printf("ID del contenido a modificar: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].id == id && contenido[i].activo) {
            printf("Nuevo título (Enter para no cambiar): ");
            char titulo[MAX_STRING];
            fgets(titulo, MAX_STRING, stdin);
            if (strlen(titulo) > 1) {
                titulo[strcspn(titulo, "\n")] = 0;
                strcpy(contenido[i].titulo, titulo);
            }
            
            printf("Nuevo año (0 para no cambiar): ");
            int año;
            scanf("%d", &año);
            getchar();
            if (año != 0) {
                contenido[i].año = año;
            }
            
            printf("Nueva duración en minutos (0 para no cambiar): ");
            int duracion;
            scanf("%d", &duracion);
            getchar();
            if (duracion != 0) {
                if (duracion >= 40 && duracion <= 300) {
                    contenido[i].duracion = duracion;
                } else {
                    printf("Duración inválida.\n");
                }
            }
            
            guardar_contenido();
            printf("¡Contenido modificado exitosamente!\n");
            pausar();
            return;
        }
    }
    
    printf("Contenido no encontrado.\n");
    pausar();
}

void eliminar_contenido() {
    limpiar_pantalla();
    printf("========== ELIMINAR CONTENIDO ==========\n");
    
    listar_contenido();
    
    printf("ID del contenido a eliminar: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].id == id && contenido[i].activo) {
            contenido[i].activo = 0;
            guardar_contenido();
            printf("¡Contenido eliminado exitosamente!\n");
            pausar();
            return;
        }
    }
    
    printf("Contenido no encontrado.\n");
    pausar();
}

void menu_contenido() {
    while (1) {
        limpiar_pantalla();
        printf("========== GESTIÓN DE CONTENIDO ==========\n\n");
        printf("1. Agregar Contenido\n");
        printf("2. Listar Contenido\n");
        printf("3. Modificar Contenido\n");
        printf("4. Eliminar Contenido\n");
        printf("5. Volver\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                agregar_contenido();
                break;
            case 2:
                listar_contenido();
                break;
            case 3:
                modificar_contenido();
                break;
            case 4:
                eliminar_contenido();
                break;
            case 5:
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// FUNCIONES DE ADMINISTRADOR - USUARIOS
// ============================================================================

void listar_usuarios() {
    limpiar_pantalla();
    printf("========== LISTA DE USUARIOS ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_usuarios; i++) {
        if (usuarios[i].activo) {
            printf("ID: %d | Email: %s | Rol: %s\n", 
                   usuarios[i].id, usuarios[i].email,
                   usuarios[i].rol == 1 ? "Admin" : "Usuario");
            encontrado = 1;
        }
    }
    
    if (!encontrado) {
        printf("No hay usuarios registrados.\n");
    }
    pausar();
}

void cambiar_rol_usuario() {
    limpiar_pantalla();
    printf("========== CAMBIAR ROL DE USUARIO ==========\n");
    
    listar_usuarios();
    
    printf("ID del usuario: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_usuarios; i++) {
        if (usuarios[i].id == id && usuarios[i].activo) {
            printf("Nuevo rol (1=Admin, 0=Usuario): ");
            int rol;
            scanf("%d", &rol);
            getchar();
            
            if (rol == 0 || rol == 1) {
                usuarios[i].rol = rol;
                guardar_usuarios();
                printf("¡Rol modificado exitosamente!\n");
            } else {
                printf("Rol inválido.\n");
            }
            pausar();
            return;
        }
    }
    
    printf("Usuario no encontrado.\n");
    pausar();
}

void eliminar_usuario() {
    limpiar_pantalla();
    printf("========== ELIMINAR USUARIO ==========\n");
    
    listar_usuarios();
    
    printf("ID del usuario a eliminar: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < cant_usuarios; i++) {
        if (usuarios[i].id == id && usuarios[i].activo) {
            usuarios[i].activo = 0;
            guardar_usuarios();
            printf("¡Usuario eliminado exitosamente!\n");
            pausar();
            return;
        }
    }
    
    printf("Usuario no encontrado.\n");
    pausar();
}

void menu_usuarios() {
    while (1) {
        limpiar_pantalla();
        printf("========== GESTIÓN DE USUARIOS ==========\n\n");
        printf("1. Listar Usuarios\n");
        printf("2. Cambiar Rol de Usuario\n");
        printf("3. Eliminar Usuario\n");
        printf("4. Volver\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                listar_usuarios();
                break;
            case 2:
                cambiar_rol_usuario();
                break;
            case 3:
                eliminar_usuario();
                break;
            case 4:
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// MENÚ DE ADMINISTRADOR
// ============================================================================

void menu_administrador() {
    while (1) {
        limpiar_pantalla();
        printf("========== MENÚ ADMINISTRADOR ==========\n\n");
        printf("1. Gestionar Géneros\n");
        printf("2. Gestionar Contenido\n");
        printf("3. Gestionar Usuarios\n");
        printf("4. Cerrar Sesión\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                menu_generos();
                break;
            case 2:
                menu_contenido();
                break;
            case 3:
                menu_usuarios();
                break;
            case 4:
                usuario_logueado_id = -1;
                usuario_logueado_rol = -1;
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// FUNCIONES DE USUARIO COMÚN - BÚSQUEDA
// ============================================================================

void buscar_contenido_por_titulo() {
    limpiar_pantalla();
    printf("========== BUSCAR CONTENIDO POR TÍTULO ==========\n");
    
    char titulo_buscar[MAX_STRING];
    printf("Ingrese el título a buscar: ");
    fgets(titulo_buscar, MAX_STRING, stdin);
    titulo_buscar[strcspn(titulo_buscar, "\n")] = 0;
    
    limpiar_pantalla();
    printf("========== RESULTADOS DE BÚSQUEDA ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].activo && strstr(contenido[i].titulo, titulo_buscar) != NULL) {
            printf("ID: %d | Título: %s\n", contenido[i].id, contenido[i].titulo);
            printf("Año: %d | Género: %s | Duración: %d min\n",
                   contenido[i].año, obtener_nombre_genero(contenido[i].id_genero), contenido[i].duracion);
            printf("Sinopsis: %s\n\n", contenido[i].sinopsis);
            encontrado = 1;
        }
    }
    
    if (!encontrado) {
        printf("No se encontraron resultados.\n");
    }
    pausar();
}

void buscar_contenido_por_genero() {
    limpiar_pantalla();
    printf("========== BUSCAR CONTENIDO POR GÉNERO ==========\n");
    
    printf("Géneros disponibles:\n");
    for (int i = 0; i < cant_generos; i++) {
        if (generos[i].activo) {
            printf("ID: %d | Nombre: %s\n", generos[i].id, generos[i].nombre);
        }
    }
    
    printf("\nID del género: ");
    int id_genero;
    scanf("%d", &id_genero);
    getchar();
    
    if (!genero_existe_y_activo(id_genero)) {
        printf("Género no válido.\n");
        pausar();
        return;
    }
    
    limpiar_pantalla();
    printf("========== CONTENIDO POR GÉNERO ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].activo && contenido[i].id_genero == id_genero) {
            printf("ID: %d | Título: %s\n", contenido[i].id, contenido[i].titulo);
            printf("Año: %d | Duración: %d min\n",
                   contenido[i].año, contenido[i].duracion);
            printf("Sinopsis: %s\n\n", contenido[i].sinopsis);
            encontrado = 1;
        }
    }
    
    if (!encontrado) {
        printf("No hay contenido en este género.\n");
    }
    pausar();
}

void menu_buscar_contenido() {
    while (1) {
        limpiar_pantalla();
        printf("========== BUSCAR CONTENIDO ==========\n\n");
        printf("1. Buscar por Título\n");
        printf("2. Buscar por Género\n");
        printf("3. Ver Todo el Contenido\n");
        printf("4. Volver\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                buscar_contenido_por_titulo();
                break;
            case 2:
                buscar_contenido_por_genero();
                break;
            case 3:
                listar_contenido();
                break;
            case 4:
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// FUNCIONES DE USUARIO COMÚN - VISUALIZACIONES
// ============================================================================

void registrar_visualizacion() {
    limpiar_pantalla();
    printf("========== REGISTRAR VISUALIZACIÓN ==========\n");
    
    printf("Contenido disponible:\n");
    listar_contenido();
    
    printf("ID del contenido: ");
    int id_contenido;
    scanf("%d", &id_contenido);
    getchar();
    
    int contenido_valido = 0;
    for (int i = 0; i < cant_contenido; i++) {
        if (contenido[i].id == id_contenido && contenido[i].activo) {
            contenido_valido = 1;
            break;
        }
    }
    
    if (!contenido_valido) {
        printf("Contenido no válido.\n");
        pausar();
        return;
    }
    
    printf("Día (1-31): ");
    int dia;
    scanf("%d", &dia);
    
    printf("Mes (1-12): ");
    int mes;
    scanf("%d", &mes);
    
    printf("Año (ej: 2026): ");
    int año;
    scanf("%d", &año);
    
    printf("Calificación (1-10): ");
    int calificacion;
    scanf("%d", &calificacion);
    getchar();
    
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || calificacion < 1 || calificacion > 10) {
        printf("Datos inválidos.\n");
        pausar();
        return;
    }
    
    // Buscar si ya existe visualización del mismo contenido en la misma fecha
    for (int i = 0; i < cant_visualizaciones; i++) {
        if (visualizaciones[i].id_usuario == usuario_logueado_id &&
            visualizaciones[i].id_contenido == id_contenido &&
            visualizaciones[i].dia == dia &&
            visualizaciones[i].mes == mes &&
            visualizaciones[i].año == año) {
            // Actualizar calificación
            visualizaciones[i].calificacion = calificacion;
            guardar_visualizaciones();
            printf("¡Visualización actualizada exitosamente!\n");
            pausar();
            return;
        }
    }
    
    // Agregar nueva visualización
    if (cant_visualizaciones >= MAX_VISUALIZACIONES) {
        printf("No hay espacio para más visualizaciones.\n");
        pausar();
        return;
    }
    
    visualizaciones[cant_visualizaciones].id = cant_visualizaciones + 1;
    visualizaciones[cant_visualizaciones].id_usuario = usuario_logueado_id;
    visualizaciones[cant_visualizaciones].id_contenido = id_contenido;
    visualizaciones[cant_visualizaciones].dia = dia;
    visualizaciones[cant_visualizaciones].mes = mes;
    visualizaciones[cant_visualizaciones].año = año;
    visualizaciones[cant_visualizaciones].calificacion = calificacion;
    
    cant_visualizaciones++;
    guardar_visualizaciones();
    printf("¡Visualización registrada exitosamente!\n");
    pausar();
}

void ver_historial() {
    limpiar_pantalla();
    printf("========== MI HISTORIAL DE VISUALIZACIONES ==========\n\n");
    
    int encontrado = 0;
    for (int i = 0; i < cant_visualizaciones; i++) {
        if (visualizaciones[i].id_usuario == usuario_logueado_id) {
            // Buscar el título del contenido
            for (int j = 0; j < cant_contenido; j++) {
                if (contenido[j].id == visualizaciones[i].id_contenido) {
                    printf("Contenido: %s\n", contenido[j].titulo);
                    printf("Fecha: %d/%d/%d | Calificación: %d/10\n",
                           visualizaciones[i].dia, visualizaciones[i].mes, visualizaciones[i].año,
                           visualizaciones[i].calificacion);
                    printf("---\n\n");
                    encontrado = 1;
                    break;
                }
            }
        }
    }
    
    if (!encontrado) {
        printf("No tienes visualizaciones registradas.\n");
    }
    pausar();
}

// ============================================================================
// FUNCIONES DE USUARIO COMÚN - REPORTES
// ============================================================================

void ver_contenido_mejor_calificado() {
    limpiar_pantalla();
    printf("========== CONTENIDO MEJOR CALIFICADO ==========\n\n");
    
    int contenido_ids[MAX_CONTENIDO];
    float contenido_calificaciones[MAX_CONTENIDO];
    int contenido_count[MAX_CONTENIDO];
    int total_contenidos = 0;
    
    // Inicializar
    for (int i = 0; i < cant_contenido; i++) {
        contenido_ids[i] = -1;
        contenido_calificaciones[i] = 0;
        contenido_count[i] = 0;
    }
    
    // Calcular calificación promedio por contenido
    for (int i = 0; i < cant_visualizaciones; i++) {
        int id_contenido = visualizaciones[i].id_contenido;
        int encontrado = 0;
        
        for (int j = 0; j < total_contenidos; j++) {
            if (contenido_ids[j] == id_contenido) {
                contenido_calificaciones[j] += visualizaciones[i].calificacion;
                contenido_count[j]++;
                encontrado = 1;
                break;
            }
        }
        
        if (!encontrado && total_contenidos < cant_contenido) {
            contenido_ids[total_contenidos] = id_contenido;
            contenido_calificaciones[total_contenidos] = visualizaciones[i].calificacion;
            contenido_count[total_contenidos] = 1;
            total_contenidos++;
        }
    }
    
    // Mostrar contenido ordenado por calificación (burbuja simple)
    for (int i = 0; i < total_contenidos; i++) {
        for (int j = i + 1; j < total_contenidos; j++) {
            float cal_i = contenido_calificaciones[i] / contenido_count[i];
            float cal_j = contenido_calificaciones[j] / contenido_count[j];
            
            if (cal_i < cal_j) {
                // Intercambiar
                int temp_id = contenido_ids[i];
                float temp_cal = contenido_calificaciones[i];
                int temp_count = contenido_count[i];
                
                contenido_ids[i] = contenido_ids[j];
                contenido_calificaciones[i] = contenido_calificaciones[j];
                contenido_count[i] = contenido_count[j];
                
                contenido_ids[j] = temp_id;
                contenido_calificaciones[j] = temp_cal;
                contenido_count[j] = temp_count;
            }
        }
    }
    
    // Mostrar resultados
    if (total_contenidos == 0) {
        printf("No hay visualizaciones registradas.\n");
    } else {
        for (int i = 0; i < total_contenidos && i < 10; i++) {
            for (int j = 0; j < cant_contenido; j++) {
                if (contenido[j].id == contenido_ids[i] && contenido[j].activo) {
                    float promedio = contenido_calificaciones[i] / contenido_count[i];
                    printf("%d. %s - Calificación promedio: %.2f/10 (%d visualizaciones)\n",
                           i + 1, contenido[j].titulo, promedio, contenido_count[i]);
                    break;
                }
            }
        }
    }
    pausar();
}

void menu_usuario_comun() {
    while (1) {
        limpiar_pantalla();
        printf("========== MENÚ USUARIO COMÚN ==========\n\n");
        printf("1. Buscar Contenido\n");
        printf("2. Registrar Visualización\n");
        printf("3. Ver Mi Historial\n");
        printf("4. Ver Contenido Mejor Calificado\n");
        printf("5. Cerrar Sesión\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                menu_buscar_contenido();
                break;
            case 2:
                registrar_visualizacion();
                break;
            case 3:
                ver_historial();
                break;
            case 4:
                ver_contenido_mejor_calificado();
                break;
            case 5:
                usuario_logueado_id = -1;
                usuario_logueado_rol = -1;
                return;
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// MENÚ PRINCIPAL
// ============================================================================

void menu_principal() {
    while (1) {
        limpiar_pantalla();
        printf("========== PLATAFORMA DE STREAMING ==========\n\n");
        printf("1. Login\n");
        printf("2. Registrarse\n");
        printf("3. Salir\n");
        printf("Elige una opción: ");
        
        int opcion;
        scanf("%d", &opcion);
        getchar();
        
        switch (opcion) {
            case 1:
                login();
                if (usuario_logueado_id != -1) {
                    return;
                }
                break;
            case 2:
                registrarse();
                break;
            case 3:
                guardar_todos_los_datos();
                printf("¡Hasta luego!\n");
                exit(0);
            default:
                printf("Opción inválida.\n");
                pausar();
        }
    }
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    cargar_todos_los_datos();
    menu_principal();
    
    // Menú según el rol del usuario
    if (usuario_logueado_rol == 1) {
        menu_administrador();
    } else {
        menu_usuario_comun();
    }
    
    guardar_todos_los_datos();
    
    return 0;
}
