#include "MyForm.h"
#include <fstream>
#include <msclr/marshal_cppstd.h>
#include <locale>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Globalization;

// Вспомогательная функция для преобразования строки в double с учетом локализации
double ParseDouble(String^ str) {
    if (String::IsNullOrEmpty(str)) {
        throw gcnew FormatException("Пустая строка");
    }

    // Заменяем запятую на точку для корректного парсинга
    str = str->Trim();
    str = str->Replace(",", ".");

    double result;
    if (!Double::TryParse(str, NumberStyles::Float, CultureInfo::InvariantCulture, result)) {
        throw gcnew FormatException("Неверный формат числа: " + str);
    }

    return result;
}

// Вспомогательная функция для преобразования строки в int
int ParseInt(String^ str) {
    if (String::IsNullOrEmpty(str)) {
        throw gcnew FormatException("Пустая строка");
    }

    str = str->Trim();

    int result;
    if (!Int32::TryParse(str, result)) {
        throw gcnew FormatException("Неверный формат целого числа: " + str);
    }

    return result;
}

[STAThread]
void main(array<String^>^ arg) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    divevo::MyForm^ form = gcnew divevo::MyForm();
    Application::Run(form);
}

System::Void divevo::MyForm::MyForm_Load(System::Object^ sender, System::EventArgs^ e)
{
    UpdateVariablesGrid();
}

System::Void divevo::MyForm::numVariables_ValueChanged(System::Object^ sender, System::EventArgs^ e)
{
    UpdateVariablesGrid();
}

System::Void divevo::MyForm::btnUpdateVariables_Click(System::Object^ sender, System::EventArgs^ e)
{
    try
    {
        // Проверка корректности введенных значений
        for (int i = 0; i < dgvVariables->RowCount; i++)
        {
            double minVal = ParseDouble(dgvVariables->Rows[i]->Cells[1]->Value->ToString());
            double maxVal = ParseDouble(dgvVariables->Rows[i]->Cells[2]->Value->ToString());

            if (minVal >= maxVal)
            {
                throw gcnew ArgumentException(String::Format("Для переменной x{0} мин. значение должно быть меньше макс. значения", i + 1));
            }
        }

        UpdateStatus("Переменные успешно обновлены");
    }
    catch (Exception^ ex)
    {
        MessageBox::Show("Ошибка при обновлении переменных: " + ex->Message,
            "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка обновления переменных");
    }
}

System::Void divevo::MyForm::btnRun_Click(System::Object^ sender, System::EventArgs^ e)
{
    ClearResults();
    progressBar->Value = 5;

    try
    {
        // Получение параметров алгоритма с использованием наших функций парсинга
        int popSize = ParseInt(tbPopSize->Text);
        double F = ParseDouble(tbF->Text);
        double CR = ParseDouble(tbCR->Text);
        int iterations = ParseInt(tbIterations->Text);
        double error = ParseDouble(tbError->Text);

        // Проверка корректности параметров
        if (popSize < 4)
        {
            throw gcnew System::ArgumentException("Размер популяции должен быть не менее 4.");
        }
        if (F < 0 || F > 2)
        {
            throw gcnew System::ArgumentException("Коэффициент F должен быть в диапазоне [0, 2].");
        }
        if (CR < 0 || CR > 1)
        {
            throw gcnew System::ArgumentException("Коэффициент CR должен быть в диапазоне [0, 1].");
        }
        if (iterations <= 0)
        {
            throw gcnew System::ArgumentException("Количество итераций должно быть положительным.");
        }

        // Проверка функции
        String^ func = tbFunction->Text;
        if (String::IsNullOrEmpty(func) || func->Trim() == "")
        {
            throw gcnew System::ArgumentException("Пожалуйста, введите корректную целевую функцию.");
        }

        // Тестовая проверка функции с отладкой
        try
        {
            int numVars = Decimal::ToInt32(numVariables->Value);
            array<double>^ testVars = gcnew array<double>(numVars);

            // Инициализируем тестовые значения
            for (int i = 0; i < numVars; i++) {
                testVars[i] = 1.0;
            }

            std::cout << "=== ТЕСТОВАЯ ПРОВЕРКА ФУНКЦИИ ===" << std::endl;
            std::cout << "Функция: " << ConvertToStdString(func) << std::endl;
            std::cout << "Количество переменных: " << numVars << std::endl;

            double testValue = ObjectiveFunction(testVars);
            std::cout << "Тестовое значение функции: " << testValue << std::endl;
            std::cout << "=== ТЕСТ ПРОЙДЕН ===" << std::endl;

            // Если функция работает, показываем информационное сообщение
            UpdateStatus("Функция проверена, запуск алгоритма...");
        }
        catch (Exception^ ex)
        {
            std::cerr << "Ошибка в целевой функции: " << ConvertToStdString(ex->Message) << std::endl;
            throw gcnew System::ArgumentException("Ошибка в целевой функции:\n" + ex->Message);
        }

        // Выполнение алгоритма дифференциальной эволюции
        DifferentialEvolution(popSize, F, CR, iterations, error);
    }
    catch (FormatException^ ex)
    {
        MessageBox::Show("Пожалуйста, введите корректные числовые значения во все поля параметров.\n\n" + ex->Message,
            "Ошибка ввода", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка ввода данных");
    }
    catch (System::ArgumentException^ ex)
    {
        MessageBox::Show(ex->Message, "Ошибка ввода", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка в параметрах");
    }
    catch (Exception^ ex)
    {
        MessageBox::Show("Произошла непредвиденная ошибка: " + ex->Message,
            "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Неизвестная ошибка");
    }

    return System::Void();
}

System::Void divevo::MyForm::btnPlot_Click(System::Object^ sender, System::EventArgs^ e)
{
    try
    {
        ClearResults();
        UpdateStatus("Построение графика...");
        progressBar->Value = 30;

        String^ func = tbFunction->Text;
        if (String::IsNullOrEmpty(func) || func->Trim() == "")
        {
            throw gcnew System::ArgumentException("Введите целевую функцию для построения графика.");
        }

        PlotFunction();
        progressBar->Value = 100;
    }
    catch (Exception^ ex)
    {
        MessageBox::Show("Ошибка при построении графика: " + ex->Message,
            "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка построения графика");
    }

    return System::Void();
}

System::Void divevo::MyForm::btnSave_Click(System::Object^ sender, System::EventArgs^ e)
{
    try {
        if (String::IsNullOrEmpty(tbBestSolution->Text))
        {
            MessageBox::Show("Нет результатов для сохранения. Сначала запустите алгоритм.",
                "Нет данных", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }

        UpdateStatus("Сохранение результатов...");
        progressBar->Value = 50;

        // Сохранение полных результатов
        std::ofstream file("de_results.txt", std::ios::out);
        if (!file.is_open()) {
            MessageBox::Show("Не удалось открыть файл для записи.",
                "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }

        // Преобразование данных
        std::string functionText = msclr::interop::marshal_as<std::string>(tbFunction->Text);
        std::string bestSolution = msclr::interop::marshal_as<std::string>(tbBestSolution->Text);
        std::string bestValue = msclr::interop::marshal_as<std::string>(tbBestValue->Text);
        std::string popSize = msclr::interop::marshal_as<std::string>(tbPopSize->Text);
        std::string F = msclr::interop::marshal_as<std::string>(tbF->Text);
        std::string CR = msclr::interop::marshal_as<std::string>(tbCR->Text);
        std::string iterations = msclr::interop::marshal_as<std::string>(tbIterations->Text);
        std::string error = msclr::interop::marshal_as<std::string>(tbError->Text);

        int numVars = Decimal::ToInt32(numVariables->Value);

        // Запись результатов
        file << "РЕЗУЛЬТАТЫ ДИФФЕРЕНЦИАЛЬНОЙ ЭВОЛЮЦИИ\n";
        file << "======================================\n\n";

        file << "Дата выполнения: " << __DATE__ << " " << __TIME__ << "\n\n";

        file << "Количество переменных: " << numVars << "\n";
        file << "Целевая функция: f(X) = " << functionText << "\n\n";

        file << "ГРАНИЦЫ ПЕРЕМЕННЫХ:\n";
        for (int i = 0; i < numVars; i++)
        {
            std::string varName = "x" + std::to_string(i + 1);
            std::string minVal = msclr::interop::marshal_as<std::string>(dgvVariables->Rows[i]->Cells[1]->Value->ToString());
            std::string maxVal = msclr::interop::marshal_as<std::string>(dgvVariables->Rows[i]->Cells[2]->Value->ToString());
            file << "  " << varName << ": [" << minVal << ", " << maxVal << "]\n";
        }
        file << "\n";

        file << "ПАРАМЕТРЫ АЛГОРИТМА:\n";
        file << "  Размер популяции: " << popSize << "\n";
        file << "  Коэффициент мутации (F): " << F << "\n";
        file << "  Вероятность кроссовера (CR): " << CR << "\n";
        file << "  Максимальное число итераций: " << iterations << "\n";
        file << "  Допустимая ошибка: " << error << "\n\n";

        file << "РЕЗУЛЬТАТЫ ОПТИМИЗАЦИИ:\n";
        file << "  Вектор X: " << bestSolution << "\n";
        file << "  f(X) = " << bestValue << "\n\n";

        file << "======================================\n";
        file << "Алгоритм дифференциальной эволюции выполнен успешно.\n";

        file.close();

        // Сохранение графика
        if (numVars <= 2)
        {
            chart->SaveImage("de_graph.png", ChartImageFormat::Png);
        }

        // Сохранение отдельных файлов для задания
        std::ofstream funcFile("function.txt", std::ios::out);
        funcFile << "Целевая функция для дифференциальной эволюции:\n";
        funcFile << "f(X) = " << functionText << "\n";
        funcFile << "Количество переменных: " << numVars << "\n";
        funcFile.close();

        std::ofstream paramFile("parameters.txt", std::ios::out);
        paramFile << "Параметры дифференциальной эволюции:\n";
        paramFile << "Размер популяции: " << popSize << "\n";
        paramFile << "Коэффициент мутации (F): " << F << "\n";
        paramFile << "Вероятность кроссовера (CR): " << CR << "\n";
        paramFile << "Максимальное число итераций: " << iterations << "\n";
        paramFile << "Допустимая ошибка: " << error << "\n";
        paramFile.close();

        // Сохранение границ переменных
        std::ofstream boundsFile("variable_bounds.txt", std::ios::out);
        boundsFile << "Границы переменных:\n";
        for (int i = 0; i < numVars; i++)
        {
            std::string varName = "x" + std::to_string(i + 1);
            std::string minVal = msclr::interop::marshal_as<std::string>(dgvVariables->Rows[i]->Cells[1]->Value->ToString());
            std::string maxVal = msclr::interop::marshal_as<std::string>(dgvVariables->Rows[i]->Cells[2]->Value->ToString());
            boundsFile << varName << ": [" << minVal << ", " << maxVal << "]\n";
        }
        boundsFile.close();

        progressBar->Value = 100;
        UpdateStatus("Результаты сохранены успешно");

        String^ message = "Файлы успешно сохранены:\n\n" +
            "• de_results.txt - полные результаты\n" +
            "• function.txt - целевая функция\n" +
            "• parameters.txt - параметры алгоритма\n" +
            "• variable_bounds.txt - границы переменных\n";

        if (numVars <= 2)
        {
            message += "• de_graph.png - график оптимизации\n";
        }

        message += "\nФайлы находятся в папке с программой.";

        MessageBox::Show(message,
            "Успешное сохранение", MessageBoxButtons::OK, MessageBoxIcon::Information);

    }
    catch (const std::exception& ex) {
        MessageBox::Show("Ошибка при сохранении файлов: " +
            msclr::interop::marshal_as<System::String^>(ex.what()),
            "Ошибка сохранения", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка сохранения");
    }

    return System::Void();
}

System::Void divevo::MyForm::btnOpen_Click(System::Object^ sender, System::EventArgs^ e)
{
    try
    {
        UpdateStatus("Открытие файлов...");

        // Проверяем существование файлов
        bool resultsExist = System::IO::File::Exists("de_results.txt");
        bool graphExist = System::IO::File::Exists("de_graph.png");
        bool functionExist = System::IO::File::Exists("function.txt");
        bool paramsExist = System::IO::File::Exists("parameters.txt");
        bool boundsExist = System::IO::File::Exists("variable_bounds.txt");

        if (!resultsExist && !graphExist && !functionExist && !paramsExist && !boundsExist)
        {
            MessageBox::Show("Сохраненные файлы не найдены. Сначала запустите алгоритм и сохраните результаты.",
                "Файлы не найдены", MessageBoxButtons::OK, MessageBoxIcon::Information);
            UpdateStatus("Файлы не найдены");
            return;
        }

        // Открываем текстовые файлы в блокноте
        if (resultsExist)
        {
            System::Diagnostics::Process::Start("notepad.exe", "de_results.txt");
        }

        if (functionExist)
        {
            System::Diagnostics::Process::Start("notepad.exe", "function.txt");
        }

        if (paramsExist)
        {
            System::Diagnostics::Process::Start("notepad.exe", "parameters.txt");
        }

        if (boundsExist)
        {
            System::Diagnostics::Process::Start("notepad.exe", "variable_bounds.txt");
        }

        // Открываем график в стандартном просмотрщике изображений
        if (graphExist)
        {
            System::Diagnostics::Process^ process = gcnew System::Diagnostics::Process();
            process->StartInfo->FileName = "de_graph.png";
            process->StartInfo->UseShellExecute = true;
            process->Start();
        }

        UpdateStatus("Файлы открыты успешно");

        // Показываем информацию о найденных файлах
        String^ message = "Открыты файлы:\n";
        if (resultsExist) message += "• de_results.txt\n";
        if (graphExist) message += "• de_graph.png\n";
        if (functionExist) message += "• function.txt\n";
        if (paramsExist) message += "• parameters.txt\n";
        if (boundsExist) message += "• variable_bounds.txt\n";

        MessageBox::Show(message, "Файлы открыты", MessageBoxButtons::OK, MessageBoxIcon::Information);

    }
    catch (Exception^ ex)
    {
        MessageBox::Show("Ошибка при открытии файлов: " + ex->Message,
            "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        UpdateStatus("Ошибка открытия файлов");
    }

    return System::Void();
}

System::Void divevo::MyForm::btnClear_Click(System::Object^ sender, System::EventArgs^ e)
{
    ClearResults();
    MessageBox::Show("Все результаты очищены.", "Очистка",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
    return System::Void();
}

System::Void divevo::MyForm::btnHelp_Click(System::Object^ sender, System::EventArgs^ e)
{
    String^ helpText =
        "ПОМОЩЬ - Дифференциальная эволюция с N переменными\n\n"
        "1. НАСТРОЙКА ПЕРЕМЕННЫХ\n"
        "   • Укажите количество переменных (1-10)\n"
        "   • Задайте минимальные и максимальные значения для каждой переменной\n"
        "   • Используйте точку или запятую для десятичных чисел (например: 0.8 или 0,8)\n"
        "   • Нажмите 'Обновить переменные' для подтверждения\n\n"
        "2. ЦЕЛЕВАЯ ФУНКЦИЯ\n"
        "   • Введите функцию используя переменные x1, x2, x3,...\n"
        "   • Примеры: x1^2 + x2^2, sin(x1)*cos(x2), exp(-x1^2-x2^2)\n"
        "   • Поддерживаются: +, -, *, /, ^, sin, cos, tan, exp, log, sqrt\n"
        "   • Используйте x, y для 1-2 переменных для совместимости\n\n"
        "3. ПАРАМЕТРЫ АЛГОРИТМА\n"
        "   • Размер популяции: 20-100 (рекомендуется 50)\n"
        "   • F (мутация): 0.5-1.5 (рекомендуется 0.8)\n"
        "   • CR (кроссовер): 0.7-1.0 (рекомендуется 0.9)\n"
        "   • Макс. итераций: 50-500\n"
        "   • Допустимая ошибка: 1e-6 (можно вводить как 0.000001)\n\n"
        "4. КНОПКИ УПРАВЛЕНИЯ\n"
        "   • ЗАПУСК DE - выполнение алгоритма оптимизации\n"
        "   • ГРАФИК ФУНКЦИИ - визуализация (до 2 переменных)\n"
        "   • СОХРАНИТЬ - сохранение результатов в файлы\n"
        "   • ОТКРЫТЬ ФАЙЛЫ - просмотр сохраненных результатов\n"
        "   • ОЧИСТИТЬ - очистка всех результатов\n"
        "   • СПРАВКА - эта информация\n"
        "   • О ПРОГРАММЕ - информация о разработке\n\n"
        "5. СОВЕТЫ\n"
        "   • Для простых функций используйте меньшую популяцию\n"
        "   • Для многомодальных функций увеличьте число итераций\n"
        "   • Графики строятся только для 1-2 переменных\n"
        "   • Результаты сохраняются в папке с программой";

    MessageBox::Show(helpText, "Справка по программе",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
    return System::Void();
}

System::Void divevo::MyForm::btnAbout_Click(System::Object^ sender, System::EventArgs^ e)
{
    String^ aboutText =
        "DE OPTIMIZER v2.0\n\n"
        "Программа для глобальной оптимизации функций\n"
        "методом дифференциальной эволюции\n\n"
        "НОВЫЕ ВОЗМОЖНОСТИ v2.0:\n"
        "• Поддержка произвольного количества переменных (1-10)\n"
        "• Настройка границ для каждой переменной\n"
        "• Использование переменных x1, x2, x3,...\n"
        "• Векторный вывод результатов\n\n"
        "ФУНКЦИОНАЛ:\n"
        "• Глобальная оптимизация функций f(x1,x2,...,xn)\n"
        "• Настройка параметров алгоритма DE\n"
        "• Визуализация процесса оптимизации\n"
        "• Сохранение результатов в файлы\n"
        "• Просмотр сохраненных файлов\n"
        "• Построение графиков функции (до 2D)\n\n"
        "АЛГОРИТМ:\n"
        "Дифференциальная эволюция (DE) - эволюционный\n"
        "алгоритм для поиска глобального минимума\n"
        "в многомерных непрерывных пространствах\n\n"
        "РАЗРАБОТЧИК: Ончурова Полина Алексеевна\n"
        "ВЕРСИЯ: 2.0\n"
        "ГОД: 2025\n\n"
        "Для курсовой работы по методам оптимизации";

    MessageBox::Show(aboutText, "О программе",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
    return System::Void();
}