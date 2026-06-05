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
    
    // Aquí irá el menú del usuario logueado
    printf("Usuario logueado: ID %d, Rol: %s\n", 
           usuario_logueado_id, 
           usuario_logueado_rol == 1 ? "Administrador" : "Usuario Común");
    
    pausar();
    guardar_todos_los_datos();
    
    return 0;
}
