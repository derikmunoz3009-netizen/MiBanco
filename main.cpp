#include <iostream>
using namespace std;

struct Cliente {
    string nom;
    int saldo;
};

struct Transaccion {
    string tipo;
    string cliente1;
    string cliente2;
    int monto;
    int saldoFinal;
};

void menu() {
    cout << "MI BANCO" << endl;
    cout << "1. Crear cliente" << endl;
    cout << "2. Ver clientes" << endl;
    cout << "3. Consignar" << endl;
    cout << "4. Retirar" << endl;
    cout << "5. Ver total de saldos" << endl;
    cout << "6. Transferir" << endl;
    cout << "7. Ver historial" << endl;
    cout << "0. Salir" << endl;
}

int main() {
    int opciones, n = 0, suma;
    Cliente banco[100];
    Transaccion historial[200];
    int t = 0; // contador de transacciones

    do {
        string nom, nom2;
        int monto;
        menu();
        cout << "opcion: ";
        cin >> opciones;

        switch (opciones) {
            case 1:
                cout << "Nombre= ";
                cin >> banco[n].nom;
                banco[n++].saldo = 0;
                break;

            case 2:
                for (int i = 0; i < n; i++) {
                    cout << banco[i].nom << " " << banco[i].saldo << endl;
                }
                break;

            case 3: // Consignar
                cout << "Nombre= ";
                cin >> nom;
                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom) {
                        cout << "Monto a consignar= ";
                        cin >> monto;
                        banco[i].saldo += monto;

                        // Guardar historial
                        historial[t++] = {"Consignar", nom, "", monto, banco[i].saldo};
                    }
                }
                break;

            case 4: // Retirar
                cout << "Nombre= ";
                cin >> nom;
                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom) {
                        cout << "Monto a retirar= ";
                        cin >> monto;
                        if (monto > banco[i].saldo) {
                            cout << "Saldo insuficiente" << endl;
                        } else {
                            banco[i].saldo -= monto;

                            // Guardar historial
                            historial[t++] = {"Retirar", nom, "", monto, banco[i].saldo};
                        }
                    }
                }
                break;

            case 5: // Total de saldos
                suma = 0;
                for (int i = 0; i < n; i++) {
                    suma += banco[i].saldo;
                }
                cout << "El total de los saldos es: " << suma << endl;
                break;

            case 6: // Transferir
                cout << "Nombre del remitente= ";
                cin >> nom;
                cout << "Nombre del destinatario= ";
                cin >> nom2;
                cout << "Monto a transferir= ";
                cin >> monto;

                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom && banco[i].saldo >= monto) {
                        for (int j = 0; j < n; j++) {
                            if (banco[j].nom == nom2) {
                                banco[i].saldo -= monto;
                                banco[j].saldo += monto;

                                // Guardar historial
                                historial[t++] = {"Transferir", nom, nom2, monto, banco[i].saldo};
                            }
                        }
                    }
                }
                break;

            case 7: // Ver historial
                cout << "HISTORIAL DE TRANSACCIONES" << endl;
                for (int i = 0; i < t; i++) {
                    cout << historial[i].tipo << " | Cliente: " << historial[i].cliente1;
                    if (historial[i].tipo == "Transferir")
                        cout << " -> " << historial[i].cliente2;
                    cout << " | Monto: " << historial[i].monto;
                    cout << " | Nuevo saldo: " << historial[i].saldoFinal << endl;
                }
                break;
        }
    } while (opciones != 0);

    return 0;
}