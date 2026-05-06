#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;


struct Usuario {
    int idUsuario;
    string nombre;
    string correo;
    string contrasena;
    string direccion;
    string metodoPago;
};

struct Producto {
    int idProducto;
    string nombre;
    string descripcion;
    double precio;
    int stock;
};

struct Comentario {
    int idComentario;
    string producto;
    string usuario;
    string contenido;
    string fecha;
};

struct CarritoItem {
    int idCarrito;
    int idUsuario;
    int idProducto;
    string nombreProducto;
};



string aMayusculas(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = toupper((unsigned char)s[i]);
    }
    return s;
}



class SistemaTienda {
public:
    vector<Usuario> usuarios;
    vector<Producto> productos;
    vector<Comentario> comentarios;
    vector<CarritoItem> carrito;
    Usuario* usuarioLogueado;

    SistemaTienda() {
        usuarioLogueado = NULL;
    }

    void inicializarDatos() {
        
        usuarios = {
            {1, "Juan Perez", "juan.perez@email.com", "Qwerty123", "Carrera 45 #10-20", "Tarjeta de credito"},
            {2, "Ana Gomez", "ana.gomez@email.com", "Pass456", "Calle 21 #35-50", "PayPal"},
            {3, "Carlos Ruiz", "carlos.ruiz@email.com", "Segura789", "Avenida Principal #100", "Transferencia bancaria"},
            {4, "Sofia Martinez", "sofia.martinez@email.com", "Clave987", "Calle 8 #20-30", "Efectivo"},
            {5, "Diego Fernandez", "diego.fernandez@email.com", "Contra654", "Carrera 77 #40-60", "Tarjeta debito"}
        };

        
        productos = {
            {1, "Laptop", "Portatil con pantalla Full HD y SSD de 512GB", 89999, 10},
            {2, "Smartphone", "Telefono con camara de 108MP y carga rapida", 49950, 20},
            {3, "Tablet", "Dispositivo con pantalla tactil de 10 pulgadas", 29999, 15},
            {4, "Auriculares", "Audifonos inalambricos con cancelacion de ruido", 12999, 25},
            {5, "Teclado", "Teclado mecanico con iluminacion RGB", 8999, 30},
            {6, "Mouse", "Raton inalambrico con sensor optico de alta precision", 5999, 50},
            {7, "Monitor", "Pantalla LED 4K de 27 pulgadas", 49900, 12},
            {8, "Impresora", "Laser multifuncional con Wi-Fi", 17999, 18},
            {9, "Camara", "Camara digital con lente profesional", 79999, 8},
            {10, "Smartwatch", "Reloj inteligente con GPS y monitoreo cardiaco", 19999, 22},
            {11, "Silla Gamer", "Silla ergonomica ajustable con soporte lumbar", 29999, 14},
            {12, "Microondas", "Horno microondas con multiples funciones", 12999, 40},
            {13, "Refrigerador", "Frigorifico doble puerta con sistema No Frost", 119999, 5},
            {14, "Lavadora", "Lavadora automatica con capacidad de 10kg", 59999, 7},
            {15, "Cafetera", "Cafetera express con vaporizador de leche", 14999, 35},
            {16, "Drone", "Drone con camara 4K y estabilizador", 69999, 9},
            {17, "Bocina Bluetooth", "Altavoz portatil con sonido envolvente", 8999, 33},
            {18, "Videocamara", "Videocamara profesional con grabacion en 4K", 99999, 6},
            {19, "TV LED", "Televisor inteligente de 55 pulgadas con HDR", 74999, 11},
            {20, "Bateria Externa", "Bateria de 20000mAh con carga rapida", 3999, 45},
            {21, "Disco Duro", "Disco duro externo de 2TB", 12999, 28},
            {22, "Memoria USB", "Pendrive de 128GB", 2999, 60},
            {23, "Router", "Router Wi-Fi 6 de alta velocidad", 19999, 16},
            {24, "Joystick", "Control inalambrico para videojuegos", 7999, 20},
            {25, "Fuente de Poder", "Fuente de alimentacion para PC de 750W", 8999, 17},
            {26, "SSD", "Unidad de almacenamiento SSD de 1TB", 14999, 32},
            {27, "Altavoces", "Par de bocinas estereo con subwoofer", 13999, 23},
            {28, "Webcam", "Camara web Full HD con microfono integrado", 6999, 37},
            {29, "Procesador", "CPU Intel i7 de ultima generacion", 34999, 9},
            {30, "Motherboard", "Placa base compatible con procesadores modernos", 19999, 13},
            {31, "Memoria RAM", "Modulo de RAM DDR4 de 16GB", 7999, 41},
            {32, "Fuente Solar", "Panel solar portatil con bateria integrada", 24999, 4},
            {33, "Control Remoto", "Mando universal para TV y dispositivos", 2499, 50},
            {34, "Termostato", "Termostato digital programable", 9999, 22},
            {35, "Smart Lock", "Cerradura electronica con huella digital", 19999, 6},
            {36, "Proyector", "Proyector LED con resolucion Full HD", 29999, 12},
            {37, "Switch Ethernet", "Switch de red de 8 puertos", 5999, 38},
            {38, "Reloj Digital", "Reloj inteligente con pantalla AMOLED", 8999, 26},
            {39, "Luces LED", "Tiras LED RGB con control remoto", 3999, 55},
            {40, "Estabilizador", "Estabilizador de voltaje para dispositivos electronicos", 15999, 10},
            {41, "Cargador Inalambrico", "Base de carga inalambrica rapida", 4999, 30},
            {42, "HDD Externo", "Disco duro portatil de 4TB", 17999, 15},
            {43, "Microfono", "Microfono profesional para grabacion", 14999, 7},
            {44, "Altavoz Inteligente", "Asistente de voz con altavoz integrado", 12999, 20},
            {45, "Antena Wi-Fi", "Amplificador de senal inalambrico", 7999, 33},
            {46, "Climatizador", "Aire acondicionado portatil con control remoto", 29999, 5},
            {47, "Raspberry Pi", "Kit de desarrollo con Raspberry Pi 4", 12999, 19},
            {48, "Capturadora", "Placa de captura de video en alta resolucion", 19999, 8},
            {49, "Smart Plug", "Enchufe inteligente compatible con asistentes virtuales", 3999, 42},
            {50, "Timbre Inteligente", "Timbre con camara y conexion a Wi-Fi", 14999, 10}
        };

       
        comentarios = {
            {1, "Laptop", "Juan Perez", "Excelente rendimiento; muy rapida.", "2025-05-01"},
            {2, "Smartphone", "Ana Gomez", "Buena camara pero la bateria dura poco.", "2025-05-03"},
            {3, "Tablet", "Carlos Ruiz", "No me gusto; pantalla de baja calidad.", "2025-05-05"},
            {4, "Auriculares", "Sofia Martinez", "Sonido aceptable; material fragil.", "2025-05-06"},
            {5, "Teclado", "Diego Fernandez", "Muy buen teclado mecanico.", "2025-05-08"},
            {6, "Mouse", "Ana Gomez", "El sensor no es tan preciso.", "2025-05-10"},
            {7, "Monitor", "Carlos Ruiz", "Colores vibrantes; muy satisfecho.", "2025-05-12"},
            {8, "Impresora", "Juan Perez", "Tarda mucho en imprimir.", "2025-05-13"},
            {9, "Camara", "Sofia Martinez", "Increible calidad de imagen.", "2025-05-15"},
            {10, "Smartwatch", "Diego Fernandez", "Buena bateria; pantalla poco brillante.", "2025-05-18"},
            {11, "Silla Gamer", "Lucia Rodriguez", "Comodidad espectacular.", "2025-05-20"},
            {12, "Microondas", "Andres Ramirez", "Calienta bien pero hace ruido.", "2025-05-22"},
            {13, "Refrigerador", "Maria Garcia", "Espacioso y enfria rapido.", "2025-05-24"},
            {14, "Lavadora", "Javier Martinez", "Lava bien; ciclo muy largo.", "2025-05-26"},
            {15, "Cafetera", "Carolina Lopez", "Hace cafe delicioso.", "2025-05-28"},
            {16, "Drone", "Daniel Castro", "Divertido; bateria dura poco.", "2025-05-30"},
            {17, "Bocina Bluetooth", "Paola Herrera", "Sonido potente.", "2025-06-01"},
            {18, "Videocamara", "Esteban Rojas", "Perfecta para grabaciones.", "2025-06-03"},
            {19, "TV LED", "Fernanda Sanchez", "Imagen excelente.", "2025-06-05"},
            {20, "Bateria Externa", "Camilo Torres", "Carga bien pero es pesada.", "2025-06-07"},
            {21, "Disco Duro", "Gabriela Suarez", "Gran capacidad de almacenamiento.", "2025-06-09"},
            {22, "Memoria USB", "Raul Espinosa", "Buen tamano; lenta transferencia.", "2025-06-11"},
            {23, "Router", "Veronica Mendoza", "Senal potente.", "2025-06-13"},
            {24, "Joystick", "Fabio Jimenez", "Comodo y resistente.", "2025-06-15"},
            {25, "Fuente de Poder", "Ricardo Vargas", "Funciona bien; cables cortos.", "2025-06-17"},
            {26, "SSD", "Silvia Gomez", "Velocidad increible.", "2025-06-19"},
            {27, "Altavoces", "Martin Aguilar", "Sonido envolvente.", "2025-06-21"},
            {28, "Webcam", "Valentina Perez", "Imagen clara; microfono regular.", "2025-06-23"},
            {29, "Procesador", "Jose Ramirez", "Rendimiento impecable.", "2025-06-25"},
            {30, "Motherboard", "Natalia Correa", "Buenas prestaciones.", "2025-06-27"},
            {31, "Memoria RAM", "Julio Fernandez", "Expande bien el rendimiento.", "2025-06-29"},
            {32, "Fuente Solar", "Amanda Castro", "Energia confiable.", "2025-07-01"},
            {33, "Control Remoto", "Pedro Duarte", "Reconoce muchos dispositivos.", "2025-07-03"},
            {34, "Termostato", "Isabela Medina", "Regula bien la temperatura.", "2025-07-05"},
            {35, "Smart Lock", "Oscar Rodriguez", "Seguridad y tecnologia.", "2025-07-07"},
            {36, "Proyector", "Cristina Vargas", "Imagen nitida.", "2025-07-09"},
            {37, "Switch Ethernet", "Mario Hernandez", "Estable.", "2025-07-11"},
            {38, "Reloj Digital", "Sofia Ramirez", "Pantalla atractiva.", "2025-07-13"},
            {39, "Luces LED", "Andrea Gutierrez", "Buenas opciones de colores.", "2025-07-15"},
            {40, "Estabilizador", "Pablo Medina", "Protege de voltajes.", "2025-07-17"},
            {41, "Cargador Inalambrico", "Patricia Lopez", "Carga rapido.", "2025-07-19"},
            {42, "HDD Externo", "Gonzalo Espinoza", "Resistente.", "2025-07-21"},
            {43, "Microfono", "Elena Herrera", "Calidad profesional.", "2025-07-23"},
            {44, "Altavoz Inteligente", "Diego Soto", "Util en casa.", "2025-07-25"},
            {45, "Antena Wi-Fi", "Miguel Rojas", "Amplifica bien la senal.", "2025-07-27"},
            {46, "Climatizador", "Estefania Carrillo", "Enfria rapido.", "2025-07-29"},
            {47, "Raspberry Pi", "Manuel Vargas", "Perfecto para proyectos.", "2025-07-31"},
            {48, "Capturadora", "Luisa Mejia", "Ideal para streaming.", "2025-08-02"},
            {49, "Smart Plug", "Victoria Torres", "Facil de conectar.", "2025-08-04"},
            {50, "Timbre Inteligente", "Federico Montoya", "Buena camara.", "2025-08-06"}
        };
    }

    bool iniciarSesion(string email, string pass) {
        for (size_t i = 0; i < usuarios.size(); i++) {
            if (usuarios[i].correo == email && usuarios[i].contrasena == pass) {
                usuarioLogueado = &usuarios[i];
                return true;
            }
        }
        return false;
    }

    void listarProductosBajoStock() {
        cout << "\n--- Productos con stock bajo (menos de 15)" << endl;
        for (size_t i = 0; i < productos.size(); i++) {
            if (productos[i].stock < 15) {
                cout << "ID: " << productos[i].idProducto << " | " << productos[i].nombre << " | Stock: " << productos[i].stock << " | Precio: $" << productos[i].precio << endl;
            }
        }
    }

    void listarComentarios(string fechaFiltro) {
        cout << "\n--- Comentarios (Desde: " << fechaFiltro << ")" << endl;
        bool encontrado = false;
        for (size_t i = 0; i < comentarios.size(); i++) {
            if (comentarios[i].fecha >= fechaFiltro) {
                cout << "Fecha: " << comentarios[i].fecha << " | Producto: " << comentarios[i].producto 
                     << " | Usuario: " << comentarios[i].usuario << " | Contenido: " << comentarios[i].contenido << endl;
                encontrado = true;
            }
        }
        if (!encontrado) cout << "No hay comentarios desde esa fecha." << endl;
    }

    void listarUsuarios() {
        cout << "\n--- Lista de Usuarios" << endl;
        for (size_t i = 0; i < usuarios.size(); i++) {
            cout << "ID: " << usuarios[i].idUsuario << " | Nombre: " << aMayusculas(usuarios[i].nombre) 
                 << " | Correo: " << usuarios[i].correo << " | Direccion: " << usuarios[i].direccion << endl;
        }
    }

    void agregarAlCarrito(int idProd) {
        for (size_t i = 0; i < productos.size(); i++) {
            if (productos[i].idProducto == idProd) {
                if (productos[i].stock > 0) {
                    int nuevoId = carrito.empty() ? 1 : carrito.back().idCarrito + 1;
                    carrito.push_back({nuevoId, usuarioLogueado->idUsuario, productos[i].idProducto, productos[i].nombre});
                    productos[i].stock--;
                    cout << "Producto " << productos[i].nombre << " agregado! Stock: " << productos[i].stock << endl;
                } else {
                    cout << "Error: Sin stock disponible." << endl;
                }
                return;
            }
        }
        cout << "Producto no encontrado." << endl;
    }

    void listarCarrito() {
        cout << "\n--- Carrito de " << usuarioLogueado->nombre << "" << endl;
        bool vacio = true;
        for (size_t i = 0; i < carrito.size(); i++) {
            if (carrito[i].idUsuario == usuarioLogueado->idUsuario) {
                cout << "ID Item: " << carrito[i].idCarrito << " | Producto: " << carrito[i].nombreProducto << endl;
                vacio = false;
            }
        }
        if(vacio) cout << "El carrito esta vacio." << endl;
    }
};

int main() {
    SistemaTienda tienda;
    tienda.inicializarDatos();

    string email, pass;
    cout << "--- SISTEMA DE TIENDA" << endl;
    cout << "Correo: "; cin >> email;
    cout << "Contrasena: "; cin >> pass;

    if (tienda.iniciarSesion(email, pass)) {
        int opcion;
        cout << "\nBienvenido, " << tienda.usuarioLogueado->nombre << "!" << endl;
        do {
            cout << "\n--- MENU PRINCIPAL" << endl;
            cout << "1. Listar Productos (Stock < 15)\n2. Ver Comentarios (Por fecha)\n3. Listar Usuarios\n4. Adicionar producto al carrito\n5. Ver mi carrito\n6. Salir\nOpcion: ";
            cin >> opcion;

            switch(opcion) {
                case 1: tienda.listarProductosBajoStock(); break;
                case 2: {
                    string fecha;
                    cout << "Ingrese fecha de inicio (AAAA-MM-DD): "; cin >> fecha;
                    tienda.listarComentarios(fecha);
                    break;
                }
                case 3: tienda.listarUsuarios(); break;
                case 4: {
                    int id;
                    cout << "Ingrese el ID del producto: "; cin >> id;
                    tienda.agregarAlCarrito(id);
                    break;
                }
                case 5: tienda.listarCarrito(); break;
                case 6: cout << "Cerrando sesion..." << endl; break;
                default: cout << "Opcion invalida." << endl;
            }
        } while (opcion != 6);
    } else {
        cout << "Error: Credenciales invalidas." << endl;
    }

    return 0;
}
