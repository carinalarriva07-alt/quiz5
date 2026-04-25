#include <iostream>
#include <string>
#include <vector>
using namespace std;



// Bloque 0 

struct Espada {
    string nombre;   // public por defecto
    int    dano;
};   // <-- quita este ';' y mira el error del compilador


// Respuesta: si da error en el compilador al quitar el ; ya que el ; es necesario para indicar el final de la estructura.



// Bloque 1

class Personaje {
public:
    // Constructor con lista de inicializacion
    Personaje(string nombre, int vida, int nivel)
        : nombre_(nombre), // asigna el parametro 'nombre' al atributo nombre_
        vida_(vida),
        nivel_(nivel) {}

    
    void mostrar() const { // const: este metodo no modifica el objeto
    cout << "[" << nivel_ << "] " << nombre_
    << " HP: " << vida_ << endl;
    }


    // Getters: acceso de lectura a atributos protegidos
    string getNombre() const { return nombre_; }
    int getVida() const { return vida_; }
    int getNivel() const { return nivel_; }

    // bloque 3
    // Agrega en class Personaje, seccion public:, antes de ~Personaje()
    virtual void atacar() const {
        cout << nombre_ << " ataca de forma basica." << endl;
        }


    // bloque 4
    // Destructor -- lo convertiremos en virtual en el Bloque 4
    virtual ~Personaje() {}

protected: // accesible desde esta clase Y desde sus clases hijas (Bloque 2)
    string nombre_;
    int vida_;
    int nivel_;
}; // <-- punto y coma obligatorio

// Bloque 2


//clase guerrero

class Guerrero : public Personaje { // hereda de Personaje
public:
    Guerrero(string nombre, int vida, int nivel,
             string arma, int fuerza)
    : Personaje(nombre, vida, nivel), // inicializa la parte Personaje primero
        arma_(arma),
        fuerza_(fuerza) {}

    void info_guerrero() const {
        cout << " Arma : " << arma_ << endl;
        cout << " Fuerza: " << fuerza_ << endl;
        }

    // bloque 3
    // Agrega en class Guerrero, seccion public:
    void atacar() const override {
        cout << nombre_ << " golpea con " << arma_ << endl;
        cout << " Dano fisico: " << fuerza_ * 2 << endl;
        }

private:
    string arma_;
    int fuerza_;
};

// clase mago

class Mago : public Personaje {
public:
    Mago(string nombre, int vida, int nivel,
        string escuela, int mana)
        : Personaje(nombre, vida, nivel), // inicializa la parte Personaje
        escuela_(escuela),
        mana_(mana) {}

    void info_mago() const {
        cout << " Escuela: " << escuela_ << endl;
        cout << " Mana : " << mana_ << endl;
    }

    // bloque 3
    void atacar() const override {
    cout << nombre_ << " lanza hechizo de " << escuela_ << endl;
    cout << "  Dano magico: " << mana_ / 2 << endl;
    }


private:
    string escuela_;
    int mana_;
};

// bloque 5
class Arquero : public Personaje {
public:
    Arquero(string nombre, int vida, int nivel,
            string arco, int precision)
        : Personaje(nombre, vida, nivel),
          arco_(arco),
          precision_(precision) {}

    
    void atacar() const override {
        cout << nombre_ << " dispara con " << arco_ << endl;
        cout << "  Precision: " << precision_ << "% "
             << "Dano: " << precision_ * 3 << endl;
    }

    
    void info_arquero() const {
        cout << "  Arco      : " << arco_      << endl;
        cout << "  Precision : " << precision_ << "%" << endl;
    }

private:
    string arco_;
    int    precision_;
    };


int main () {

    // bloque 0

    cout<< "Bloque 0" << endl;
    Espada e;
    e.nombre = "Hacha";
    e.dano   = 42;
    cout << e.nombre << " -- dano: " << e.dano << endl;

    cout << endl;

    // bloque 1

    cout<< "Bloque 1" << endl;

    Personaje p("Thorin", 100, 5);
    p.mostrar();

    Personaje elara( "Elara", 85, 3);
    elara.mostrar();

    cout << endl;


    // bloque 2

    cout<< "Bloque 2" << endl;

    Guerrero g("Thorin", 100, 5, "Hacha de Guerra", 42);
    g.mostrar(); // HEREDADO de Personaje -- no lo escribiste en Guerrero
    g.info_guerrero(); // PROPIO de Guerrero
    cout << endl;

    Mago m("Elara", 75, 7, "Fuego", 120);
    m.mostrar(); // HEREDADO de Personaje
    m.info_mago(); // PROPIO de Mago
    cout << endl;

    Guerrero rangar( "Rangar", 120, 8, "Espada Runa", 58);
    rangar.mostrar();
    rangar.info_guerrero();
    cout << endl;

    Mago Seraphina ( "Seraphina", 60, 9, "Hielo", 200);
    Seraphina.mostrar();
    Seraphina.info_mago();
    cout << endl;

    // bloque 3

    cout<< "Bloque 3" << endl;
    Personaje a("Aldeano", 30, 1);

    Guerrero b("Thorin", 100, 5, "Hacha de Guerra", 42);
    
    Mago c("Elara", 75, 7, "Fuego", 120);
   
    a.atacar(); // version base del padre
    b.atacar(); // override de Guerrero
    c.atacar(); // override de Mago

    // Nota: se modifico el nombre de p y g para que compile y no se confunda con los bloque de arriba las declaraciones.


    cout<< endl;

   // bloque 4

   cout<< "Bloque 4" << endl;

   vector<Personaje*> partida;

    partida.push_back(new Personaje("Aldeano", 30, 1)); // Personaje: "Aldeano", 30, 1
    partida.push_back(new Guerrero("Thorin", 100, 5, "Hacha de Guerra", 42)); // Guerrero: "Thorin", 100, 5, "Hacha de Guerra", 42
    partida.push_back(new Mago("Elara", 75, 7, "Fuego", 120)); // Mago: "Elara", 75, 7, "Fuego", 120
    partida.push_back(new Guerrero("Ragnar", 120, 8, "Espada Runa", 58)); // Guerrero: "Ragnar", 120, 8, "Espada Runa", 58
    partida.push_back(new Arquero  ("Ana",90,  6, "Arco de fuego",    85));
    partida.push_back(new Arquero  ("Lucas",80,  4, "Arco de hielo",  70));
    
    cout << "=== RONDA DE COMBATE ===" << endl;
    for (Personaje* p : partida) {
        p->mostrar(); // dispatch virtual -- ejecuta mostrar() de Personaje
        p->atacar(); // dispatch virtual -- cada objeto responde a su manera
        cout << endl;
    }

    // Liberar memoria: delete activa el destructor virtual correcto
    for (Personaje* p : partida) delete p;

    cout<< endl;




    return 0;


}
