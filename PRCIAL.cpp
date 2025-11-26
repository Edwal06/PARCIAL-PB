#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <windows.h>

using namespace std;

struct Usuario {
    int idUsuario;
    string nombre;
    string correoElectronico;
    string contrasena;
    string direccion;
    string metodoDePago;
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
    string nombreProducto;
    string nombreUsuario;
    string comentario;
    string fecha;
};

struct CarritoDeCompras {
    int idCarrito;
    Usuario usuario;
    vector<Producto> productos;
    double subtotal;
    double impuestos;
};

vector<Usuario> usuarios;
vector<Producto> productos;
vector<Comentario> comentarios;
vector<CarritoDeCompras> carritos;

// Función para dividir una línea en partes usando un delimitador
vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Cargar los usuarios desde archivo
void cargarUsuarios() {
    ifstream archivo("Usuarios.txt");
    if (!archivo) return;

    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        vector<string> d = split(linea, ',');
        if (d.size() >= 6) {
            Usuario u;
            u.idUsuario = stoi(d[0]);
            u.nombre = d[1];
            u.correoElectronico = d[2];
            u.contrasena = d[3];
            u.direccion = d[4];
            u.metodoDePago = d[5];
            usuarios.push_back(u);
        }
    }
}

// Cargar los productos desde archivo
void cargarProductos() {
    ifstream archivo("Productos.txt");
    if (!archivo) return;

    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        vector<string> d = split(linea, ',');
        if (d.size() >= 5) {
            Producto p;
            p.idProducto = stoi(d[0]);
            p.nombre = d[1];
            p.descripcion = d[2];
            p.precio = stod(d[3]);
            p.stock = stoi(d[4]);
            productos.push_back(p);
        }
    }
}

// Cargar los comentarios desde archivo
void cargarComentarios() {
    ifstream archivo("Comentarios.txt");
    if (!archivo) return;

    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        vector<string> d = split(linea, ',');
        if (d.size() >= 5) {
            Comentario c;
            c.idComentario = stoi(d[0]);
            c.nombreProducto = d[1];
            c.nombreUsuario = d[2];
            c.comentario = d[3];
            c.fecha = d[4];
            comentarios.push_back(c);
        }
    }
}

// Verificar que los archivos existen
void verificarArchivos() {
    cout << "\nArchivos detectados:\n";

    cout << "- Usuarios.txt: " << (ifstream("Usuarios.txt") ? "CARGADO" : "NO ENCONTRADO") << endl;
    cout << "- Productos.txt: " << (ifstream("Productos.txt") ? "CARGADO" : "NO ENCONTRADO") << endl;
    cout << "- Comentarios.txt: " << (ifstream("Comentarios.txt") ? "CARGADO" : "NO ENCONTRADO") << endl;

    system("cd");
}

// Cargar todos los datos del sistema
void cargarDatos() {
    cout << "Cargando datos...\n";
    Sleep(1000);
    cargarUsuarios();
    cargarProductos();
    cargarComentarios();
}

// Iniciar sesión
Usuario* iniciarSesion() {
    string correo, clave;
    cout << "\nCorreo: ";
    cin >> correo;
    cout << "Contraseña: ";
    cin >> clave;

    for (auto &u : usuarios)
        if (u.correoElectronico == correo && u.contrasena == clave)
            return &u;

    cout << "Credenciales incorrectas.\n";
    return nullptr;
}

// Listar productos con stock bajo
void listarProductosBajoStock() {
    cout << "\nProductos con stock menor a 15:\n";

    bool encontrado = false;
    for (auto &p : productos)
        if (p.stock < 15) {
            cout << p.idProducto << " | " << p.nombre << " | Stock: " << p.stock << endl;
            encontrado = true;
        }

    if (!encontrado) cout << "No hay productos con stock bajo.\n";
}

// Convertir fecha a número para comparación
int fechaADias(const string& f) {
    if (f.size() == 10 && f[4]=='-' && f[7]=='-')
        return stoi(f.substr(0,4))*10000 + stoi(f.substr(5,2))*100 + stoi(f.substr(8,2));
    return 0;
}

// Listar comentarios desde una fecha
void listarComentariosDesdeFecha() {
    string fecha;
    cout << "\nFecha (YYYY-MM-DD): ";
    cin >> fecha;

    int ref = fechaADias(fecha);
    if (ref == 0) {
        cout << "Formato inválido.\n";
        return;
    }

    cout << "\nComentarios desde " << fecha << ":\n";
    bool encontrado = false;

    for (auto &c : comentarios)
        if (fechaADias(c.fecha) >= ref) {
            cout << c.nombreProducto << " | " << c.nombreUsuario 
                 << " | " << c.comentario << " | " << c.fecha << endl;
            encontrado = true;
        }

    if (!encontrado) cout << "No hay comentarios.\n";
}

// Mostrar todos los productos
void mostrarProductos() {
    cout << "\nLista de productos:\n";
    for (auto &p : productos)
        cout << p.idProducto << " | " << p.nombre << " | $" << p.precio << " | Stock: " << p.stock << endl;
}

// Listar todos los usuarios
void listarUsuarios() {
    cout << "\nLista de usuarios:\n";

    for (auto &u : usuarios) {
        cout << "ID: " << u.idUsuario << endl;
        cout << "Nombre: " << u.nombre << endl;
        cout << "Correo: " << u.correoElectronico << endl;
        cout << "Dirección: " << u.direccion << endl;
        cout << "Método de Pago: " << u.metodoDePago << endl;
        cout << "--------------------------\n";
    }
}

// Guardar carrito en archivo
void guardarCarritoEnArchivo(const CarritoDeCompras& c) {
    ofstream archivo("Carrito_" + to_string(c.usuario.idUsuario) + ".txt");

    archivo << "CARRITO DE COMPRA\n";
    archivo << "Usuario: " << c.usuario.nombre << endl;
    archivo << "ID Carrito: " << c.idCarrito << endl;
    archivo << "------------------\n";

    for (auto &p : c.productos)
        archivo << p.nombre << " | $" << p.precio << endl;

    archivo << "\nSubtotal: $" << c.subtotal << endl;
    archivo << "Impuestos: $" << c.impuestos << endl;
    archivo << "Total: $" << c.subtotal + c.impuestos << endl;
}

// Agregar un producto al carrito
void agregarAlCarrito(Usuario* usuario) {
    mostrarProductos();

    int id, cantidad;
    cout << "\nID del producto: ";
    cin >> id;
    cout << "Cantidad: ";
    cin >> cantidad;

    Producto* p = nullptr;
    for (auto &pr : productos)
        if (pr.idProducto == id)
            p = &pr;

    if (!p) { cout << "Producto no encontrado.\n"; return; }
    if (p->stock < cantidad) { cout << "Stock insuficiente.\n"; return; }

    CarritoDeCompras* carrito = nullptr;

    for (auto &c : carritos)
        if (c.usuario.idUsuario == usuario->idUsuario)
            carrito = &c;

    if (!carrito) {
        CarritoDeCompras nuevo;
        nuevo.idCarrito = carritos.size() + 1;
        nuevo.usuario = *usuario;

        for (int i=0; i<cantidad; i++)
            nuevo.productos.push_back(*p);

        nuevo.subtotal = p->precio * cantidad;
        nuevo.impuestos = nuevo.subtotal * 0.19;

        carritos.push_back(nuevo);
        guardarCarritoEnArchivo(nuevo);
    }
    else {
        for (int i=0; i<cantidad; i++)
            carrito->productos.push_back(*p);

        carrito->subtotal += p->precio * cantidad;
        carrito->impuestos = carrito->subtotal * 0.19;

        guardarCarritoEnArchivo(*carrito);
    }

    p->stock -= cantidad;
    cout << "Producto agregado correctamente.\n";
}

// Listar carrito del usuario
void listarCarrito(Usuario* usuario) {
    CarritoDeCompras* carrito = nullptr;

    for (auto &c : carritos)
        if (c.usuario.idUsuario == usuario->idUsuario)
            carrito = &c;

    if (!carrito) {
        cout << "Carrito vacío.\n";
        return;
    }

    cout << "\nCarrito actual:\n";

    for (auto &p : carrito->productos)
        cout << p.nombre << " | $" << p.precio << endl;

    cout << "Subtotal: $" << carrito->subtotal << endl;
    cout << "Impuestos: $" << carrito->impuestos << endl;
    cout << "Total: $" << carrito->subtotal + carrito->impuestos << endl;
}

// REPORTES

// 1. Los 5 productos con menor stock
void reporteProductosMenorStock() {
    cout << "\nProductos con menor stock:\n";

    vector<Producto> copia = productos;

    sort(copia.begin(), copia.end(),
         [](Producto a, Producto b) { return a.stock < b.stock; });

    for (int i=0; i<5 && i<copia.size(); i++)
        cout << copia[i].idProducto << " | " << copia[i].nombre 
             << " | Stock: " << copia[i].stock << endl;
}

// 2. Cantidad de comentarios en una fecha exacta
void reporteCantidadComentariosPorFecha() {
    string fecha;
    cout << "\nFecha (YYYY-MM-DD): ";
    cin >> fecha;

    int count = 0;
    for (auto &c : comentarios)
        if (c.fecha == fecha)
            count++;

    cout << "Cantidad de comentarios: " << count << endl;
}

// 3. Precio máximo y mínimo
void reportePrecioMaximoMinimo() {
    if (productos.empty()) return;

    double minP = productos[0].precio;
    double maxP = productos[0].precio;

    for (auto &p : productos) {
        if (p.precio < minP) minP = p.precio;
        if (p.precio > maxP) maxP = p.precio;
    }

    cout << "\nPrecio mínimo: $" << minP << endl;
    cout << "Precio máximo: $" << maxP << endl;
}

// Submenú de reportes
void menuReportes() {
    int op;
    do {
        cout << "\n--- REPORTES ---\n";
        cout << "1. Los 5 productos con menor stock\n";
        cout << "2. Cantidad de comentarios por fecha\n";
        cout << "3. Precio máximo y mínimo\n";
        cout << "0. Volver\n";
        cin >> op;

        switch (op) {
            case 1: reporteProductosMenorStock(); break;
            case 2: reporteCantidadComentariosPorFecha(); break;
            case 3: reportePrecioMaximoMinimo(); break;
        }

    } while (op != 0);
}

// Menú principal del usuario
void menuUsuario(Usuario* usuario) {
    int opcion;
    do {
        cout << "\n=== MENÚ PRINCIPAL ===\n";
        cout << "1. Listar Productos con stock bajo\n";
        cout << "2. Comentarios desde una fecha\n";
        cout << "3. Listar usuarios\n";
        cout << "4. Adicionar productos al carrito\n";
        cout << "5. Listar productos del carrito\n";
        cout << "6. Reportes\n";
        cout << "0. Cerrar sesión\n";
        cin >> opcion;

        switch (opcion) {
            case 1: listarProductosBajoStock(); break;
            case 2: listarComentariosDesdeFecha(); break;
            case 3: listarUsuarios(); break;
            case 4: agregarAlCarrito(usuario); break;
            case 5: listarCarrito(usuario); break;
            case 6: menuReportes(); break;
            case 0: break;
        }

    } while (opcion != 0);
}

int main() {
    setlocale(LC_ALL, "spanish");

    verificarArchivos();
    cargarDatos();

    int opcion;

    do {
        cout << "\n=== SISTEMA E-COMMERCE ===\n";
        cout << "1. Iniciar sesión\n";
        cout << "0. Salir\n";
        cin >> opcion;

        if (opcion == 1) {
            Usuario* u = iniciarSesion();
            if (u) menuUsuario(u);
        }

    } while (opcion != 0);

    cout << "Hasta luego.\n";
    return 0;
}
