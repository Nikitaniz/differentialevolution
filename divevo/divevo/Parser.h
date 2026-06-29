// Parser.h
#pragma once

#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <stack>
#include <map>
#include <stdexcept>
#include <sstream>
#include <cmath>
#include <functional>
#include <regex>
#include <iostream>
#include <vector>
#include <algorithm>
#include <locale>
#include <cctype>

class MathParser {
private:
    static std::string preprocessExpression(std::string expr) {
        // Удаляем все пробелы
        expr.erase(std::remove_if(expr.begin(), expr.end(), ::isspace), expr.end());

        // Заменяем запятые на точки
        std::replace(expr.begin(), expr.end(), ',', '.');

        // Преобразуем ^ в ** для совместимости с pow
        for (size_t i = 0; i < expr.length(); i++) {
            if (expr[i] == '^') {
                expr.replace(i, 1, "**");
                i++;
            }
        }

        // Добавляем * между цифрой и переменной или функцией
        for (size_t i = 0; i < expr.length() - 1; i++) {
            if ((isdigit(expr[i]) && isalpha(expr[i + 1])) ||
                (isdigit(expr[i]) && expr[i + 1] == '(') ||
                (expr[i] == ')' && (isalpha(expr[i + 1]) || expr[i + 1] == '(')) ||
                (isalpha(expr[i]) && expr[i] != '*' && isdigit(expr[i + 1]))) {
                expr.insert(i + 1, "*");
            }
        }

        return expr;
    }

    static bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }

    static bool isPowerOperator(const std::string& token) {
        return token == "**";
    }

    static int getPrecedence(const std::string& op) {
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/") return 2;
        if (op == "**") return 3;
        return 0;
    }

    static double applyOperator(double a, double b, const std::string& op) {
        if (op == "+") return a + b;
        if (op == "-") return a - b;
        if (op == "*") return a * b;
        if (op == "/") {
            if (b == 0) throw std::runtime_error("Деление на ноль");
            return a / b;
        }
        if (op == "**") return pow(a, b);
        throw std::runtime_error("Неизвестный оператор: " + op);
    }

    static double applyFunction(const std::string& func, double arg) {
        if (func == "sin") return sin(arg);
        else if (func == "cos") return cos(arg);
        else if (func == "tan") return tan(arg);
        else if (func == "log") {
            if (arg <= 0) throw std::runtime_error("Логарифм от неположительного числа");
            return log(arg);
        }
        else if (func == "exp") return exp(arg);
        else if (func == "sqrt") {
            if (arg < 0) throw std::runtime_error("Корень из отрицательного числа");
            return sqrt(arg);
        }
        else if (func == "abs") return fabs(arg);
        else throw std::runtime_error("Неизвестная функция: " + func);
    }

    static bool isFunction(const std::string& token) {
        static const std::vector<std::string> functions = {
            "sin", "cos", "tan", "log", "exp", "sqrt", "abs"
        };
        return std::find(functions.begin(), functions.end(), token) != functions.end();
    }

    static std::vector<std::string> tokenize(const std::string& expr) {
        std::vector<std::string> tokens;
        std::string current;

        for (size_t i = 0; i < expr.length(); i++) {
            char c = expr[i];

            // Проверяем на оператор "**"
            if (c == '*') {
                if (i + 1 < expr.length() && expr[i + 1] == '*') {
                    if (!current.empty()) {
                        tokens.push_back(current);
                        current.clear();
                    }
                    tokens.push_back("**");
                    i++; // Пропускаем второй символ '*'
                    continue;
                }
            }

            if (isalpha(c)) {
                current += c;
            }
            else if (isdigit(c) || c == '.') {
                if (!current.empty() && isalpha(current[0])) {
                    tokens.push_back(current);
                    current.clear();
                }
                current += c;
            }
            else if (c == '(' || c == ')' || isOperator(c) || c == ',') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
                tokens.push_back(std::string(1, c));
            }
            else {
                // Другие символы (например, ** уже обработан)
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
                tokens.push_back(std::string(1, c));
            }
        }

        if (!current.empty()) {
            tokens.push_back(current);
        }

        return tokens;
    }

    static double evaluateRPN(const std::vector<std::string>& tokens,
        const std::map<std::string, double>& variables) {
        std::stack<double> values;

        for (const auto& token : tokens) {
            if (isOperator(token[0]) || token == "**") {
                if (values.size() < 2) {
                    throw std::runtime_error("Недостаточно операндов для оператора " + token);
                }
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                values.push(applyOperator(a, b, token));
            }
            else if (isFunction(token)) {
                if (values.empty()) {
                    throw std::runtime_error("Недостаточно аргументов для функции " + token);
                }
                double arg = values.top(); values.pop();
                values.push(applyFunction(token, arg));
            }
            else if (token == "(" || token == ")" || token == ",") {
                // Игнорируем скобки и запятые в RPN
                continue;
            }
            else {
                // Число или переменная
                try {
                    // Пробуем как число
                    char* end;
                    double val = std::strtod(token.c_str(), &end);
                    if (*end == '\0') {
                        values.push(val);
                    }
                    else {
                        // Это переменная
                        // Сначала ищем точное совпадение
                        auto it = variables.find(token);
                        if (it != variables.end()) {
                            values.push(it->second);
                        }
                        else {
                            // Пробуем найти переменную в другом регистре
                            std::string lowerToken = token;
                            std::transform(lowerToken.begin(), lowerToken.end(), lowerToken.begin(), ::tolower);

                            for (const auto& var : variables) {
                                std::string lowerVar = var.first;
                                std::transform(lowerVar.begin(), lowerVar.end(), lowerVar.begin(), ::tolower);
                                if (lowerVar == lowerToken) {
                                    values.push(var.second);
                                    break;
                                }
                            }

                            // Если не нашли, проверяем, есть ли такой токен в переменных
                            bool found = false;
                            for (const auto& var : variables) {
                                if (var.first == token) {
                                    values.push(var.second);
                                    found = true;
                                    break;
                                }
                            }

                            if (!found) {
                                throw std::runtime_error("Неизвестная переменная: " + token);
                            }
                        }
                    }
                }
                catch (...) {
                    throw std::runtime_error("Ошибка при разборе токена: " + token);
                }
            }
        }

        if (values.size() != 1) {
            std::stringstream ss;
            ss << "Некорректное выражение. Осталось " << values.size() << " значений в стеке.";
            throw std::runtime_error(ss.str());
        }

        return values.top();
    }

    static std::vector<std::string> shuntingYard(const std::vector<std::string>& tokens) {
        std::vector<std::string> output;
        std::stack<std::string> ops;

        for (const auto& token : tokens) {
            if (isdigit(token[0]) || (token[0] == '.' && token.length() > 1)) {
                output.push_back(token);
            }
            else if (isalpha(token[0]) && !isFunction(token)) {
                output.push_back(token);
            }
            else if (isFunction(token)) {
                ops.push(token);
            }
            else if (token == ",") {
                while (!ops.empty() && ops.top() != "(") {
                    output.push_back(ops.top());
                    ops.pop();
                }
            }
            else if (isOperator(token[0]) || token == "**") {
                while (!ops.empty() && (isOperator(ops.top()[0]) || ops.top() == "**") &&
                    ((token != "**" && getPrecedence(ops.top()) >= getPrecedence(token)) ||
                        (token == "**" && getPrecedence(ops.top()) > getPrecedence(token)))) {
                    output.push_back(ops.top());
                    ops.pop();
                }
                ops.push(token);
            }
            else if (token == "(") {
                ops.push(token);
            }
            else if (token == ")") {
                while (!ops.empty() && ops.top() != "(") {
                    output.push_back(ops.top());
                    ops.pop();
                }
                if (ops.empty()) {
                    throw std::runtime_error("Несбалансированные скобки");
                }
                ops.pop(); // Убираем "("
                if (!ops.empty() && isFunction(ops.top())) {
                    output.push_back(ops.top());
                    ops.pop();
                }
            }
        }

        while (!ops.empty()) {
            if (ops.top() == "(") {
                throw std::runtime_error("Несбалансированные скобки");
            }
            output.push_back(ops.top());
            ops.pop();
        }

        return output;
    }

public:
    // Простой метод для парсинга выражений с функциями
    static double ParseAndCompute(const std::string& expression, const std::map<std::string, double>& variables) {
        try {
            std::string processed = preprocessExpression(expression);
            std::cout << "Обработанное выражение: " << processed << std::endl;

            std::vector<std::string> tokens = tokenize(processed);

            std::cout << "Токены: ";
            for (const auto& t : tokens) std::cout << "[" << t << "] ";
            std::cout << std::endl;

            std::vector<std::string> rpn = shuntingYard(tokens);

            std::cout << "RPN (обратная польская запись): ";
            for (const auto& t : rpn) std::cout << t << " ";
            std::cout << std::endl;

            double result = evaluateRPN(rpn, variables);
            std::cout << "Результат: " << result << std::endl;

            return result;
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка парсинга: " << e.what() << std::endl;
            std::cerr << "Выражение: " << expression << std::endl;
            throw std::runtime_error(std::string("Ошибка в выражении: ") + e.what());
        }
    }

    // Метод для обратной совместимости
    static double ParseAndCompute(const std::string& expression, double x, double y) {
        std::map<std::string, double> vars;
        vars["x"] = x;
        vars["y"] = y;
        vars["X"] = x;
        vars["Y"] = y;

        // Добавляем x1, x2 для совместимости
        vars["x1"] = x;
        vars["x2"] = y;
        vars["X1"] = x;
        vars["X2"] = y;

        return ParseAndCompute(expression, vars);
    }
};

#endif // PARSER_H