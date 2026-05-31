#pragma once

// -------------------------------------------------------
// Nodo de la lista enlazada simple
// -------------------------------------------------------
template<typename T>
struct TNodoLista
{
    T Dato;
    TNodoLista<T>* Siguiente;

    TNodoLista(const T& InDato)
        : Dato(InDato), Siguiente(nullptr) {}
};

// -------------------------------------------------------
// Lista enlazada simple generica (template)
// -------------------------------------------------------
template<typename T>
class TListaEnlazada
{
public:
    TListaEnlazada();

    void Agregar(const T& Elemento);         // Inserta al final  O(n)
    void AgregarAlInicio(const T& Elemento); // Inserta al inicio O(1)
    bool Eliminar(int32 Indice);             // Elimina por indice O(n)
    T    Obtener(int32 Indice) const;        // Acceso por indice  O(n)
    int32 Tamanio() const;
    bool  EstaVacia() const;
    void  Limpiar();

    TNodoLista<T>* GetCabeza() const;        // Para iteracion manual

private:
    TNodoLista<T>* Cabeza;
    int32 Cantidad;
};

// =======================================================
// Implementaciones (deben estar en el .h por ser template)
// =======================================================

template<typename T>
TListaEnlazada<T>::TListaEnlazada()
    : Cabeza(nullptr), Cantidad(0)
{}

template<typename T>
void TListaEnlazada<T>::Agregar(const T& Elemento)
{
    TNodoLista<T>* NuevoNodo = new TNodoLista<T>(Elemento);
    if (!Cabeza)
    {
        Cabeza = NuevoNodo;
    }
    else
    {
        TNodoLista<T>* Actual = Cabeza;
        while (Actual->Siguiente)
            Actual = Actual->Siguiente;
        Actual->Siguiente = NuevoNodo;
    }
    Cantidad++;
}

template<typename T>
void TListaEnlazada<T>::AgregarAlInicio(const T& Elemento)
{
    TNodoLista<T>* NuevoNodo = new TNodoLista<T>(Elemento);
    NuevoNodo->Siguiente = Cabeza;
    Cabeza = NuevoNodo;
    Cantidad++;
}

template<typename T>
bool TListaEnlazada<T>::Eliminar(int32 Indice)
{
    if (Indice < 0 || Indice >= Cantidad || !Cabeza)
        return false;

    TNodoLista<T>* AEliminar = nullptr;

    if (Indice == 0)
    {
        AEliminar = Cabeza;
        Cabeza = Cabeza->Siguiente;
    }
    else
    {
        TNodoLista<T>* Anterior = Cabeza;
        for (int32 i = 0; i < Indice - 1; i++)
            Anterior = Anterior->Siguiente;

        AEliminar = Anterior->Siguiente;
        Anterior->Siguiente = AEliminar->Siguiente;
    }

    delete AEliminar;
    Cantidad--;
    return true;
}

template<typename T>
T TListaEnlazada<T>::Obtener(int32 Indice) const
{
    check(Indice >= 0 && Indice < Cantidad);
    TNodoLista<T>* Actual = Cabeza;
    for (int32 i = 0; i < Indice; i++)
        Actual = Actual->Siguiente;
    return Actual->Dato;
}

template<typename T>
int32 TListaEnlazada<T>::Tamanio() const
{
    return Cantidad;
}

template<typename T>
bool TListaEnlazada<T>::EstaVacia() const
{
    return Cantidad == 0;
}

template<typename T>
void TListaEnlazada<T>::Limpiar()
{
    TNodoLista<T>* Actual = Cabeza;
    while (Actual)
    {
        TNodoLista<T>* Siguiente = Actual->Siguiente;
        delete Actual;
        Actual = Siguiente;
    }
    Cabeza = nullptr;
    Cantidad = 0;
}

template<typename T>
TNodoLista<T>* TListaEnlazada<T>::GetCabeza() const
{
    return Cabeza;
}
