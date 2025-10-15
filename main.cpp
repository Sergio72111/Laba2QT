#include <QCoreApplication>
#include <QTextStream>
#include <QString>
#include <cmath>

using namespace Qt;
// Класс для обработки ввода/вывода
class InputHandler {
public:
    // Конструктор: связывает входной поток с stdin и выходной с stdout
    InputHandler() : m_input(stdin), m_output(stdout) {}

    // Метод для запроса числа у пользователя
    double getNumber(const QString& prompt)
    {
        while (true) {
            m_output << prompt << flush;
            QString input = m_input.readLine();
            bool ok;
            double number = input.toDouble(&ok);

            if (ok) {
                return number;
            } else {
                m_output << "Error! Please enter a valid number." << endl;
            }
        }
    }

    // Метод для получения строки с операцией
    QString getOperation(const QString& prompt)
    {
        m_output << prompt << flush;           // Выводим приглашение
        return m_input.readLine().trimmed();   // Считываем строку и убираем пробелы
    }

    // Метод для получения ответа (y/n)
    QString getYesNo(const QString& prompt)
    {
        m_output << prompt << flush;                // Выводим приглашение
        return m_input.readLine().trimmed().toLower(); // Читаем строку и приводим к нижнему регистру
    }

    // Метод для вывода сообщения
    void displayMessage(const QString& message)
    {
        m_output << message << endl;   // Просто выводим сообщение
    }

private:
    QTextStream m_input;   // Поток для ввода
    QTextStream m_output;  // Поток для вывода
};

// Класс для выполнения математических операций
class Calculator {
public:
    // Перечисление доступных операций
    enum Operation {
        Add,
        Subtract,
        Multiply,
        Divide,
        Power,
        SquareRoot,
        Unknown
    };

    Calculator() {}  // Пустой конструктор

    // Метод вычислений: принимает операцию и два числа (второе число по умолчанию = 0)
    double calculate(Operation operation, double a, double b = 0)
    {
        switch (operation) {
        case Add:
            return a + b;
        case Subtract:
            return a - b;
        case Multiply:
            return a * b;
        case Divide:
            if (b == 0) {    // Проверка деления на ноль
                throw std::runtime_error("Division by zero!");
            }
            return a / b;
        case Power:
            return std::pow(a, b);
        case SquareRoot:
            if (a < 0) {    // Проверка отрицательного числа
                throw std::runtime_error("Cannot calculate square root of negative number!");
            }
            return std::sqrt(a);
        default:         // Если операция не распознана
            throw std::runtime_error("Unknown operation!");
        }
    }

    // Метод преобразования строки в тип операции
    Operation stringToOperation(const QString& opStr)
    {
        if (opStr == "+") return Add;
        if (opStr == "-") return Subtract;
        if (opStr == "*") return Multiply;
        if (opStr == "/") return Divide;
        if (opStr == "^") return Power;
        if (opStr == "sqrt") return SquareRoot;
        return Unknown;   // Если ничего не подошло
    }

    // Метод преобразования операции обратно в строку
    QString operationToString(Operation operation)
    {
        switch (operation) {
        case Add: return "+";
        case Subtract: return "-";
        case Multiply: return "*";
        case Divide: return "/";
        case Power: return "^";
        case SquareRoot: return "sqrt"; // Для вывода sqrt текстом
        default: return "?";            // Если операция неизвестна
        }
    }

    // Метод для форматированного вывода результата квадратного корня
    QString formatSquareRoot(double number, double result)
    {
        return QString("sqrt(%1) = %2").arg(number).arg(result);
    }
};

// Главный класс приложения
class CalculatorApp {
public:
    // Конструктор: создаём обработчик ввода и калькулятор
    CalculatorApp() : m_inputHandler(), m_calculator() {}

    // Метод запуска приложения
    void run()
    {
        // Вывод приветствия
        m_inputHandler.displayMessage("=== ADVANCED CALCULATOR ===");
        m_inputHandler.displayMessage("Available operations: +, -, *, /, ^, sqrt");
        m_inputHandler.displayMessage("");

        while (true) {   // Основной цикл работы калькулятора
            try {
                // Запрашиваем операцию
                QString opStr = m_inputHandler.getOperation(
                    "Enter operation (+, -, *, /, ^, sqrt): ");

                // Преобразуем строку в операцию
                Calculator::Operation operation = m_calculator.stringToOperation(opStr);

                //
                if (operation == Calculator::Unknown) {
                    m_inputHandler.displayMessage("Error: Unknown operation!");
                    continue;   // Возврат к началу цикла
                }

                double result;
                double a, b;

                // Обработка унарной операции (sqrt)
                if (operation == Calculator::SquareRoot) {
                    a = m_inputHandler.getNumber("Enter number: ");   // Читаем число
                    result = m_calculator.calculate(operation, a);   // Считаем результат
                    // Выводим в специальном формате sqrt(x) = y
                    m_inputHandler.displayMessage(
                        QString("Result: %1").arg(m_calculator.formatSquareRoot(a, result)));
                } else {
                    // Обработка бинарных операций
                    a = m_inputHandler.getNumber("Enter first number: ");
                    b = m_inputHandler.getNumber("Enter second number: ");
                    result = m_calculator.calculate(operation, a, b);
                    // Вывод результата в формате: a op b = result
                    m_inputHandler.displayMessage(
                        QString("Result: %1 %2 %3 = %4")
                            .arg(a)
                            .arg(m_calculator.operationToString(operation))
                            .arg(b)
                            .arg(result));
                }

            } catch (const std::exception& e) {
                m_inputHandler.displayMessage(QString("Error: %1").arg(e.what()));
            }

            // Запрос у пользователя: продолжить или нет
            QString answer = m_inputHandler.getYesNo("\nContinue? (y/n): ");
            if (answer != "y") {   // Если не "y", то завершаем программу
                m_inputHandler.displayMessage("Goodbye!");
                break;
            }
            m_inputHandler.displayMessage("");
        }
    }

private:
    InputHandler m_inputHandler;
    Calculator m_calculator;
};

// Точка входа в программу
int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);   // Создаём объект приложения Qt (обязателен)

    CalculatorApp calculatorApp;   // Создаём объект калькулятора
    calculatorApp.run();           // Запускаем основной цикл калькулятора

    return 0;
}
