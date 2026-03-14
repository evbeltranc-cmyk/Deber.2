//
//  main.cpp
//  Deber 1
//
//  Created by Valeria on 8/2/26.
//
/*
Herramienta usada - ChatGPT
Propósito del uso: Apoyo en comprensión del problema, estructura del
programa,validaciones de entrada y formato de salida.
Aceptado: Estructura general, lógica paso a paso y ejemplos
explicativos.
Rechazado: Copiar código sin entender.
Integración: El código fue adaptado y comprendi.
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <vector>

using namespace std;    //Todo lo que viene de la libreria estandar de C++//


// [AI-START]
/*using std::cin;
using std::cout;
using std::string;*/
// [AI-END]





//Declarar funciones//

// Devuelve timestamp actual del sistema

string timestampActual() {
    std::time_t t = std::time(nullptr);
    std::tm tm = *std::localtime(&t);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

// Limpia espacios al inicio y final

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}


string mayusculas (string s) {
    for (char &ch : s) ch =
        static_cast<char>(std::toupper(static_cast<unsigned
        char>(ch)));
        return s;
}

///-----------------//

// [AI-START]

bool letrastres(const string& s) {
    if (s.size() != 3) return false;    //verificar que sean tres caracteres//
    for (char ch : s) {
        if (! std::isalpha(static_cast<unsigned char>(ch)))   //verificar que todas sean letras//
            return false;
    }
    return true;
}
///
// [AI-END]





// Pide un codigo de divisa valido (3 letras)

//Captura de identificación del par de divisas (base/cotizada)

//validador de letras,numeros,tres caracteres//

string leerDivisa (const string& divisa) {
    while (true) {
        cout << divisa;
        string codigo;
        cin >> codigo;
        
        
        if (letrastres(codigo)) {
            return mayusculas(codigo);
        }
        
        cout << "Error: debe tener 3 letras (A-Z). Ejemplo: USD, EUR.\n";
        
    }
}



//Valida que numero sea positivo//

long double numeroPositivo (const string& tasa) {
    while (true) {
        cout<< tasa;
        long double x;
        cin>> x;
        
        if (cin.fail()) {
            cin.clear();
            
            cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            
            cout << " Error: ingresa un número válido.\n";
            continue;
        }
        
        if (x > 0) return x;
        cout << " Error: el valor debe ser mayor que 0.\n";
        
    }
}


// Formatea con separador de miles y dos decimales fijos
//coma=miles
//punto=decimales
    
    string formatoMoneda (long double value, int decimals = 2) {
    //asegurar decimales fijos en string
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimals) <<
    value;
    string s = oss.str();
    
    
//separar parte entera y decimal
    
    string intPart, fracPart;
    size_t dotPos = s.find('.');
    if (dotPos == string::npos) {
    intPart = s;
    fracPart = "";
    } else {
    intPart = s.substr(0, dotPos);
    fracPart = s.substr(dotPos); // incluye '.'
    }
    

    
        
//manejar signo
    bool neg = false;
    if (!intPart.empty() && intPart[0] == '-') {
    neg = true;
    intPart = intPart.substr(1);
    }
    
//insertar comas cada 3 digitos desde el final
    
    string withSep;
    int count = 0;
    for (int i = static_cast<int>(intPart.size()) - 1; i >=
    0; --i) {
        withSep.insert(withSep.begin(), intPart[i]);
        count++;
        if (count == 3 && i != 0) {
            withSep.insert(withSep.begin(), ',');
            count = 0;
        }
    }
            if (neg) withSep.insert(withSep.begin(), '-');
            return withSep + fracPart;
    }

string readLineAfterCin(const string& prompt) {
    cout << prompt;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // limpiar salto previo
    string line;
    std::getline(cin, line);

    // Si quedó vacío, ponemos timestamp automático
    if (trim(line).empty()) {
        return timestampActual();
    }
    return line;
}
    

//Imprimir reporte

void printSnapshotReport(
    const string& base,
    const string& quote,
    const string& timestamp,
    long double bid,
    long double ask,
    long double baseAmount
) {
    // Validaciones mínimas por seguridad (aunque ya validamos antes)
    if (bid <= 0 || ask <= 0 || ask < bid) {
        cout << "Error interno: bid/ask inválidos.\n";
        return;
    }
    
    // [AI-START]

    long double spread = ask - bid;
    long double spreadPct = (spread / ask) * 100.0L;

    long double mid = (bid + ask) / 2.0L;

    long double convertedBid = baseAmount * bid;
    long double convertedAsk = baseAmount * ask;
    long double convertedMid = baseAmount * mid;
    
    // [AI-END]

    // Conversión inversa
    // [AI-START]
    long double inverseMid = 1.0L / mid;

    cout << "\n==================== QuantaFX - Market Snapshot ====================\n";
    cout << "Par:               " << base << "/" << quote << "\n";
    cout << "Timestamp:         " << timestamp << "\n\n";

    cout << std::fixed << std::setprecision(6);
    cout << "Bid (compra):      " << (double)bid << "  (" << quote << " por 1 " << base << ")\n";
    cout << "Ask (venta):       " << (double)ask << "  (" << quote << " por 1 " << base << ")\n";
    cout << "Spread:            " << (double)spread
         << "  (" << std::setprecision(3) << (double)spreadPct << "%)\n";
    cout << std::setprecision(6);
    cout << "Mid (promedio):    " << (double)mid << "\n";

    cout << "\n--- Conversión principal (monto ingresado) ---\n";
    cout << std::setprecision(2);
    cout << "Monto base:        " << formatoMoneda(baseAmount, 2) << " " << base << "\n";
    cout << "Convertido (Bid):  " << formatoMoneda(convertedBid, 2) << " " << quote << "\n";
    cout << "Convertido (Mid):  " << formatoMoneda(convertedMid, 2) << " " << quote << "\n";
    cout << "Convertido (Ask):  " << formatoMoneda(convertedAsk, 2) << " " << quote << "\n";

    cout << "\n--- Conversión inversa (MID) ---\n";
    cout << std::setprecision(6);
    cout << "1 " << quote << " = " << (double)inverseMid << " " << base << "\n";

    cout << "\n--- Escenarios rápidos (MID) ---\n";
    std::vector<long double> escenarios = {100.0L, 1000.0L, 10000.0L};

    cout << std::setprecision(2);
    cout << "Base\t\tConvertido\n";
    for (long double m : escenarios) {
        long double conv = m * mid;
        cout << formatoMoneda(m, 2) << " " << base << "\t"
             << formatoMoneda(conv, 2) << " " << quote << "\n";
    }

    cout << "=====================================================================\n";
}

// [AI-END]

bool askContinue() {
    while (true) {
        cout << "¿Deseas registrar otro snapshot? (s/n): ";
        string ans;
        cin >> ans;
        if (ans.empty()) continue;
        
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(ans[0])));
        if (c == 's') return true;
        if (c == 'n') return false;
        cout << " Respuesta inválida. Escribe 's' o 'n'.\n";
    }
}


// Inicio

int main(){
    cout << "=== QuantaFX Snapshot Console ===\n\n";
    
    do{
        // Divisas
        string base, quote;
        while (true) {
            base = leerDivisa("Ingresa moneda BASE (3 letras, ej: USD): ");
            quote = leerDivisa("Ingresa moneda COTIZADA (3 letras, ej: EUR): ");
            if (base != quote) break;
            cout << "Error: La moneda BASE y la COTIZADA no pueden ser iguales.\n\n";
        }
        
        // Bid/Ask
        long double bid, ask;
        while (true) {
            bid = numeroPositivo("Ingresa BID (compra) (>0): ");
            ask = numeroPositivo("Ingresa ASK (venta) (>0): ");
            if (ask >= bid) break;
            cout << "Error: ASK debe ser mayor o igual que BID.\n";
        }
        
        // [AI-START]
        
        // Monto base positivo
        long double baseAmount = numeroPositivo("Ingresa el monto en moneda BASE (>0): ");
        
        // Timestamp (si vacío → automático)
        string timestamp = readLineAfterCin("Ingresa el timestamp: presiona enter");
        
        // Reporte completo (ya calcula todo adentro)
        printSnapshotReport(base, quote, timestamp, bid, ask, baseAmount);
        
        
        // [AI-END]
    } while (askContinue());
    
    cout << "Programa finalizado.\n";
    return 0;
}


        




