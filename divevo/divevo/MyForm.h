#pragma once

#include <Windows.h>
#include <iostream>
#include <cmath>
#include <random>
#include <msclr/marshal.h>
#include <string>
#include <sstream>
#include <stack>
#include <map>
#include <vector>
#include "Parser.h"
#include <vcclr.h> 
#include <regex>
#include <algorithm>
#using <System.Windows.Forms.DataVisualization.dll>

namespace divevo {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;

    // Для Chart нужно использовать полное имя
    using Chart = System::Windows::Forms::DataVisualization::Charting::Chart;
    using ChartArea = System::Windows::Forms::DataVisualization::Charting::ChartArea;
    using Series = System::Windows::Forms::DataVisualization::Charting::Series;
    using SeriesChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType;
    using ChartImageFormat = System::Windows::Forms::DataVisualization::Charting::ChartImageFormat;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
            InitializeVariables();
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private: System::Windows::Forms::GroupBox^ groupBoxParameters;
    private: System::Windows::Forms::GroupBox^ groupBoxVariables;
    private: System::Windows::Forms::GroupBox^ groupBoxResults;
    private: System::Windows::Forms::Label^ labelTitle;
    private: System::Windows::Forms::Label^ labelFunction;
    private: System::Windows::Forms::TextBox^ tbFunction;
    private: System::Windows::Forms::Label^ labelPopSize;
    private: System::Windows::Forms::TextBox^ tbPopSize;
    private: System::Windows::Forms::Label^ labelF;
    private: System::Windows::Forms::TextBox^ tbF;
    private: System::Windows::Forms::Label^ labelCR;
    private: System::Windows::Forms::TextBox^ tbCR;
    private: System::Windows::Forms::Label^ labelIterations;
    private: System::Windows::Forms::TextBox^ tbIterations;
    private: System::Windows::Forms::Label^ labelError;
    private: System::Windows::Forms::TextBox^ tbError;
    private: Chart^ chart;
    private: System::Windows::Forms::RichTextBox^ rtbResults;
    private: System::Windows::Forms::Label^ labelBestSolution;
    private: System::Windows::Forms::TextBox^ tbBestSolution;
    private: System::Windows::Forms::TextBox^ tbBestValue;
    private: System::Windows::Forms::Label^ labelValue;
    private: System::Windows::Forms::ProgressBar^ progressBar;
    private: System::Windows::Forms::Label^ labelStatus;
    private: System::Windows::Forms::Label^ labelNumVariables;
    private: System::Windows::Forms::NumericUpDown^ numVariables;
    private: System::Windows::Forms::DataGridView^ dgvVariables;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colVariableName;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colMinValue;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colMaxValue;
    private: System::Windows::Forms::Button^ btnUpdateVariables;

           // Панель с кнопками
    private: System::Windows::Forms::Panel^ panelControls;
    private: System::Windows::Forms::Button^ btnRun;
    private: System::Windows::Forms::Button^ btnPlot;
    private: System::Windows::Forms::Button^ btnSave;
    private: System::Windows::Forms::Button^ btnOpen;
    private: System::Windows::Forms::Button^ btnClear;
    private: System::Windows::Forms::Button^ btnHelp;
    private: System::Windows::Forms::Button^ btnAbout;

    private: List<Dictionary<String^, double>^>^ variableBounds;

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
            ChartArea^ chartArea1 = (gcnew ChartArea());
            Series^ series1 = (gcnew Series());
            Series^ series2 = (gcnew Series());
            this->groupBoxParameters = (gcnew System::Windows::Forms::GroupBox());
            this->labelNumVariables = (gcnew System::Windows::Forms::Label());
            this->numVariables = (gcnew System::Windows::Forms::NumericUpDown());
            this->labelError = (gcnew System::Windows::Forms::Label());
            this->tbError = (gcnew System::Windows::Forms::TextBox());
            this->labelIterations = (gcnew System::Windows::Forms::Label());
            this->tbIterations = (gcnew System::Windows::Forms::TextBox());
            this->labelCR = (gcnew System::Windows::Forms::Label());
            this->tbCR = (gcnew System::Windows::Forms::TextBox());
            this->labelF = (gcnew System::Windows::Forms::Label());
            this->tbF = (gcnew System::Windows::Forms::TextBox());
            this->labelPopSize = (gcnew System::Windows::Forms::Label());
            this->tbPopSize = (gcnew System::Windows::Forms::TextBox());
            this->labelFunction = (gcnew System::Windows::Forms::Label());
            this->tbFunction = (gcnew System::Windows::Forms::TextBox());
            this->groupBoxVariables = (gcnew System::Windows::Forms::GroupBox());
            this->btnUpdateVariables = (gcnew System::Windows::Forms::Button());
            this->dgvVariables = (gcnew System::Windows::Forms::DataGridView());
            this->colVariableName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMinValue = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMaxValue = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->labelTitle = (gcnew System::Windows::Forms::Label());
            this->groupBoxResults = (gcnew System::Windows::Forms::GroupBox());
            this->tbBestSolution = (gcnew System::Windows::Forms::TextBox());
            this->labelValue = (gcnew System::Windows::Forms::Label());
            this->tbBestValue = (gcnew System::Windows::Forms::TextBox());
            this->labelBestSolution = (gcnew System::Windows::Forms::Label());
            this->rtbResults = (gcnew System::Windows::Forms::RichTextBox());
            this->chart = (gcnew Chart());
            this->progressBar = (gcnew System::Windows::Forms::ProgressBar());
            this->labelStatus = (gcnew System::Windows::Forms::Label());
            this->panelControls = (gcnew System::Windows::Forms::Panel());
            this->btnRun = (gcnew System::Windows::Forms::Button());
            this->btnPlot = (gcnew System::Windows::Forms::Button());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->btnOpen = (gcnew System::Windows::Forms::Button());
            this->btnClear = (gcnew System::Windows::Forms::Button());
            this->btnHelp = (gcnew System::Windows::Forms::Button());
            this->btnAbout = (gcnew System::Windows::Forms::Button());
            this->groupBoxParameters->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numVariables))->BeginInit();
            this->groupBoxVariables->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvVariables))->BeginInit();
            this->groupBoxResults->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart))->BeginInit();
            this->panelControls->SuspendLayout();
            this->SuspendLayout();
            // 
            // groupBoxParameters
            // 
            this->groupBoxParameters->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(240)), static_cast<System::Int32>(static_cast<System::Byte>(248)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->groupBoxParameters->Controls->Add(this->labelNumVariables);
            this->groupBoxParameters->Controls->Add(this->numVariables);
            this->groupBoxParameters->Controls->Add(this->labelError);
            this->groupBoxParameters->Controls->Add(this->tbError);
            this->groupBoxParameters->Controls->Add(this->labelIterations);
            this->groupBoxParameters->Controls->Add(this->tbIterations);
            this->groupBoxParameters->Controls->Add(this->labelCR);
            this->groupBoxParameters->Controls->Add(this->tbCR);
            this->groupBoxParameters->Controls->Add(this->labelF);
            this->groupBoxParameters->Controls->Add(this->tbF);
            this->groupBoxParameters->Controls->Add(this->labelPopSize);
            this->groupBoxParameters->Controls->Add(this->tbPopSize);
            this->groupBoxParameters->Controls->Add(this->labelFunction);
            this->groupBoxParameters->Controls->Add(this->tbFunction);
            this->groupBoxParameters->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->groupBoxParameters->Location = System::Drawing::Point(12, 50);
            this->groupBoxParameters->Name = L"groupBoxParameters";
            this->groupBoxParameters->Size = System::Drawing::Size(320, 280); // Увеличенная высота с 260 до 280
            this->groupBoxParameters->TabIndex = 0;
            this->groupBoxParameters->TabStop = false;
            this->groupBoxParameters->Text = L"Параметры алгоритма";
            // 
            // labelNumVariables
            // 
            this->labelNumVariables->AutoSize = true;
            this->labelNumVariables->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelNumVariables->Location = System::Drawing::Point(10, 220); // Сдвинуто вниз с 200
            this->labelNumVariables->Name = L"labelNumVariables";
            this->labelNumVariables->Size = System::Drawing::Size(164, 16);
            this->labelNumVariables->TabIndex = 13;
            this->labelNumVariables->Text = L"Количество переменных:";
            // 
            // numVariables
            // 
            this->numVariables->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->numVariables->Location = System::Drawing::Point(180, 218); // Сдвинуто вниз с 198
            this->numVariables->Maximum = System::Decimal(gcnew cli::array< System::Int32>(4) { 10, 0, 0, 0 });
            this->numVariables->Minimum = System::Decimal(gcnew cli::array< System::Int32>(4) { 1, 0, 0, 0 });
            this->numVariables->Name = L"numVariables";
            this->numVariables->Size = System::Drawing::Size(130, 22);
            this->numVariables->TabIndex = 12;
            this->numVariables->Value = System::Decimal(gcnew cli::array< System::Int32>(4) { 2, 0, 0, 0 });
            this->numVariables->ValueChanged += gcnew System::EventHandler(this, &MyForm::numVariables_ValueChanged);
            // 
            // labelError
            // 
            this->labelError->AutoSize = true;
            this->labelError->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelError->Location = System::Drawing::Point(10, 250); // Сдвинуто вниз с 230
            this->labelError->Name = L"labelError";
            this->labelError->Size = System::Drawing::Size(141, 16);
            this->labelError->TabIndex = 11;
            this->labelError->Text = L"Допустимая ошибка:";
            // 
            // tbError
            // 
            this->tbError->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbError->Location = System::Drawing::Point(180, 247); // Сдвинуто вниз с 227
            this->tbError->Name = L"tbError";
            this->tbError->Size = System::Drawing::Size(130, 22);
            this->tbError->TabIndex = 10;
            this->tbError->Text = L"1e-6";
            // 
            // labelIterations
            // 
            this->labelIterations->AutoSize = true;
            this->labelIterations->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelIterations->Location = System::Drawing::Point(10, 190); // Сдвинуто вниз с 170
            this->labelIterations->Name = L"labelIterations";
            this->labelIterations->Size = System::Drawing::Size(134, 16);
            this->labelIterations->TabIndex = 9;
            this->labelIterations->Text = L"Макс. итераций:";
            // 
            // tbIterations
            // 
            this->tbIterations->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbIterations->Location = System::Drawing::Point(180, 187); // Сдвинуто вниз с 167
            this->tbIterations->Name = L"tbIterations";
            this->tbIterations->Size = System::Drawing::Size(130, 22);
            this->tbIterations->TabIndex = 8;
            this->tbIterations->Text = L"100";
            // 
            // labelCR
            // 
            this->labelCR->AutoSize = true;
            this->labelCR->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelCR->Location = System::Drawing::Point(10, 160); // Сдвинуто вниз с 140
            this->labelCR->Name = L"labelCR";
            this->labelCR->Size = System::Drawing::Size(124, 16);
            this->labelCR->TabIndex = 7;
            this->labelCR->Text = L"CR (кроссовер):";
            // 
            // tbCR
            // 
            this->tbCR->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbCR->Location = System::Drawing::Point(180, 157); // Сдвинуто вниз с 137
            this->tbCR->Name = L"tbCR";
            this->tbCR->Size = System::Drawing::Size(130, 22);
            this->tbCR->TabIndex = 6;
            this->tbCR->Text = L"0,9";
            // 
            // labelF
            // 
            this->labelF->AutoSize = true;
            this->labelF->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelF->Location = System::Drawing::Point(10, 130); // Сдвинуто вниз с 110
            this->labelF->Name = L"labelF";
            this->labelF->Size = System::Drawing::Size(110, 16);
            this->labelF->TabIndex = 5;
            this->labelF->Text = L"F (мутация):";
            // 
            // tbF
            // 
            this->tbF->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbF->Location = System::Drawing::Point(180, 127); // Сдвинуто вниз с 107
            this->tbF->Name = L"tbF";
            this->tbF->Size = System::Drawing::Size(130, 22);
            this->tbF->TabIndex = 4;
            this->tbF->Text = L"0,8";
            // 
            // labelPopSize
            // 
            this->labelPopSize->AutoSize = true;
            this->labelPopSize->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelPopSize->Location = System::Drawing::Point(10, 100); // Сдвинуто вниз с 80
            this->labelPopSize->Name = L"labelPopSize";
            this->labelPopSize->Size = System::Drawing::Size(144, 16);
            this->labelPopSize->TabIndex = 3;
            this->labelPopSize->Text = L"Размер популяции:";
            // 
            // tbPopSize
            // 
            this->tbPopSize->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbPopSize->Location = System::Drawing::Point(180, 97); // Сдвинуто вниз с 77
            this->tbPopSize->Name = L"tbPopSize";
            this->tbPopSize->Size = System::Drawing::Size(130, 22);
            this->tbPopSize->TabIndex = 2;
            this->tbPopSize->Text = L"50";
            // 
            // labelFunction
            // 
            this->labelFunction->AutoSize = true;
            this->labelFunction->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelFunction->Location = System::Drawing::Point(10, 25);
            this->labelFunction->Name = L"labelFunction";
            this->labelFunction->Size = System::Drawing::Size(132, 16);
            this->labelFunction->TabIndex = 1;
            this->labelFunction->Text = L"Целевая функция:";
            // 
            // tbFunction
            // 
            this->tbFunction->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbFunction->Location = System::Drawing::Point(10, 45);
            this->tbFunction->Multiline = true;
            this->tbFunction->Name = L"tbFunction";
            this->tbFunction->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->tbFunction->Size = System::Drawing::Size(300, 70); // Увеличенная высота с 50 до 70
            this->tbFunction->TabIndex = 0;
            this->tbFunction->Text = L"x1^2 + x2^2";
            // 
            // groupBoxVariables
            // 
            this->groupBoxVariables->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(240)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(240)));
            this->groupBoxVariables->Controls->Add(this->btnUpdateVariables);
            this->groupBoxVariables->Controls->Add(this->dgvVariables);
            this->groupBoxVariables->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->groupBoxVariables->Location = System::Drawing::Point(12, 340); // Сдвинуто вниз с 320 до 340
            this->groupBoxVariables->Name = L"groupBoxVariables";
            this->groupBoxVariables->Size = System::Drawing::Size(320, 220);
            this->groupBoxVariables->TabIndex = 13;
            this->groupBoxVariables->TabStop = false;
            this->groupBoxVariables->Text = L"Переменные (диапазон значений)";
            // 
            // btnUpdateVariables
            // 
            this->btnUpdateVariables->BackColor = System::Drawing::Color::DarkSlateBlue;
            this->btnUpdateVariables->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnUpdateVariables->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnUpdateVariables->ForeColor = System::Drawing::Color::White;
            this->btnUpdateVariables->Location = System::Drawing::Point(10, 180);
            this->btnUpdateVariables->Name = L"btnUpdateVariables";
            this->btnUpdateVariables->Size = System::Drawing::Size(300, 30);
            this->btnUpdateVariables->TabIndex = 1;
            this->btnUpdateVariables->Text = L"Обновить переменные";
            this->btnUpdateVariables->UseVisualStyleBackColor = false;
            this->btnUpdateVariables->Click += gcnew System::EventHandler(this, &MyForm::btnUpdateVariables_Click);
            // 
            // dgvVariables
            // 
            this->dgvVariables->AllowUserToAddRows = false;
            this->dgvVariables->AllowUserToDeleteRows = false;
            this->dgvVariables->BackgroundColor = System::Drawing::Color::White;
            this->dgvVariables->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvVariables->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
                this->colVariableName,
                    this->colMinValue, this->colMaxValue
            });
            this->dgvVariables->Location = System::Drawing::Point(10, 35);
            this->dgvVariables->Name = L"dgvVariables";
            this->dgvVariables->RowHeadersVisible = false;
            this->dgvVariables->RowTemplate->Height = 24;
            this->dgvVariables->Size = System::Drawing::Size(300, 140);
            this->dgvVariables->TabIndex = 0;
            // 
            // colVariableName
            // 
            this->colVariableName->HeaderText = L"Переменная";
            this->colVariableName->Name = L"colVariableName";
            this->colVariableName->ReadOnly = true;
            this->colVariableName->Width = 80;
            // 
            // colMinValue
            // 
            this->colMinValue->HeaderText = L"Мин.";
            this->colMinValue->Name = L"colMinValue";
            this->colMinValue->Width = 80;
            // 
            // colMaxValue
            // 
            this->colMaxValue->HeaderText = L"Макс.";
            this->colMaxValue->Name = L"colMaxValue";
            this->colMaxValue->Width = 80;
            // 
            // labelTitle
            // 
            this->labelTitle->AutoSize = true;
            this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelTitle->ForeColor = System::Drawing::Color::DarkBlue;
            this->labelTitle->Location = System::Drawing::Point(12, 12);
            this->labelTitle->Name = L"labelTitle";
            this->labelTitle->Size = System::Drawing::Size(438, 30);
            this->labelTitle->TabIndex = 1;
            this->labelTitle->Text = L"Дифференциальная эволюция - Оптимизация";
            // 
            // groupBoxResults
            // 
            this->groupBoxResults->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(240)));
            this->groupBoxResults->Controls->Add(this->tbBestSolution);
            this->groupBoxResults->Controls->Add(this->labelValue);
            this->groupBoxResults->Controls->Add(this->tbBestValue);
            this->groupBoxResults->Controls->Add(this->labelBestSolution);
            this->groupBoxResults->Controls->Add(this->rtbResults);
            this->groupBoxResults->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->groupBoxResults->Location = System::Drawing::Point(12, 570); // Сдвинуто вниз с 550 до 570
            this->groupBoxResults->Name = L"groupBoxResults";
            this->groupBoxResults->Size = System::Drawing::Size(320, 200);
            this->groupBoxResults->TabIndex = 2;
            this->groupBoxResults->TabStop = false;
            this->groupBoxResults->Text = L"Результаты оптимизации";
            // 
            // tbBestSolution
            // 
            this->tbBestSolution->BackColor = System::Drawing::Color::LightYellow;
            this->tbBestSolution->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbBestSolution->Location = System::Drawing::Point(10, 170);
            this->tbBestSolution->Multiline = true;
            this->tbBestSolution->Name = L"tbBestSolution";
            this->tbBestSolution->ReadOnly = true;
            this->tbBestSolution->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->tbBestSolution->Size = System::Drawing::Size(300, 20);
            this->tbBestSolution->TabIndex = 8;
            this->tbBestSolution->TextAlign = System::Windows::Forms::HorizontalAlignment::Left;
            // 
            // labelValue
            // 
            this->labelValue->AutoSize = true;
            this->labelValue->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelValue->Location = System::Drawing::Point(10, 250);
            this->labelValue->Name = L"labelValue";
            this->labelValue->Size = System::Drawing::Size(152, 16);
            this->labelValue->TabIndex = 7;
            this->labelValue->Text = L"Значение функции:";
            this->labelValue->Visible = false;
            // 
            // tbBestValue
            // 
            this->tbBestValue->BackColor = System::Drawing::Color::LightYellow;
            this->tbBestValue->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->tbBestValue->ForeColor = System::Drawing::Color::DarkRed;
            this->tbBestValue->Location = System::Drawing::Point(180, 147);
            this->tbBestValue->Name = L"tbBestValue";
            this->tbBestValue->ReadOnly = true;
            this->tbBestValue->Size = System::Drawing::Size(130, 22);
            this->tbBestValue->TabIndex = 4;
            this->tbBestValue->TextAlign = System::Windows::Forms::HorizontalAlignment::Center;
            this->tbBestValue->Visible = false;
            // 
            // labelBestSolution
            // 
            this->labelBestSolution->AutoSize = true;
            this->labelBestSolution->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelBestSolution->ForeColor = System::Drawing::Color::DarkGreen;
            this->labelBestSolution->Location = System::Drawing::Point(10, 150);
            this->labelBestSolution->Name = L"labelBestSolution";
            this->labelBestSolution->Size = System::Drawing::Size(131, 16);
            this->labelBestSolution->TabIndex = 1;
            this->labelBestSolution->Text = L"Лучший вектор X:";
            // 
            // rtbResults
            // 
            this->rtbResults->BackColor = System::Drawing::Color::White;
            this->rtbResults->Font = (gcnew System::Drawing::Font(L"Consolas", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->rtbResults->Location = System::Drawing::Point(10, 35);
            this->rtbResults->Name = L"rtbResults";
            this->rtbResults->ReadOnly = true;
            this->rtbResults->Size = System::Drawing::Size(300, 110);
            this->rtbResults->TabIndex = 0;
            this->rtbResults->Text = L"Запустите алгоритм для получения результатов...";
            // 
            // chart
            // 
            this->chart->BackColor = System::Drawing::Color::WhiteSmoke;
            chartArea1->Area3DStyle->Enable3D = true;
            chartArea1->Area3DStyle->Inclination = 30;
            chartArea1->Area3DStyle->IsRightAngleAxes = false;
            chartArea1->Area3DStyle->Perspective = 10;
            chartArea1->Area3DStyle->Rotation = 10;
            chartArea1->Area3DStyle->WallWidth = 0;
            chartArea1->AxisX->LabelStyle->Format = L"F2";
            chartArea1->AxisX->Title = L"Ось X";
            chartArea1->AxisY->LabelStyle->Format = L"F2";
            chartArea1->AxisY->Title = L"Ось Y";
            chartArea1->Name = L"ChartArea1";
            this->chart->ChartAreas->Add(chartArea1);
            this->chart->Location = System::Drawing::Point(340, 50);
            this->chart->Name = L"chart";
            series1->BorderWidth = 2;
            series1->ChartArea = L"ChartArea1";
            series1->ChartType = SeriesChartType::Point;
            series1->Color = System::Drawing::Color::Red;
            series1->LegendText = L"Популяция";
            series1->MarkerSize = 6;
            series1->Name = L"Population";
            series2->BorderWidth = 3;
            series2->ChartArea = L"ChartArea1";
            series2->ChartType = SeriesChartType::Line;
            series2->Color = System::Drawing::Color::Blue;
            series2->LegendText = L"Лучшее значение";
            series2->Name = L"BestValue";
            this->chart->Series->Add(series1);
            this->chart->Series->Add(series2);
            this->chart->Size = System::Drawing::Size(600, 400);
            this->chart->TabIndex = 10;
            this->chart->Text = L"chart";
            // 
            // progressBar
            // 
            this->progressBar->Location = System::Drawing::Point(12, 775); // Сдвинуто вниз с 755 до 775
            this->progressBar->Name = L"progressBar";
            this->progressBar->Size = System::Drawing::Size(928, 20);
            this->progressBar->TabIndex = 11;
            // 
            // labelStatus
            // 
            this->labelStatus->AutoSize = true;
            this->labelStatus->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Italic, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->labelStatus->ForeColor = System::Drawing::Color::DarkSlateGray;
            this->labelStatus->Location = System::Drawing::Point(12, 800); // Сдвинуто вниз с 780 до 800
            this->labelStatus->Name = L"labelStatus";
            this->labelStatus->Size = System::Drawing::Size(123, 15);
            this->labelStatus->TabIndex = 12;
            this->labelStatus->Text = L"Готов к работе...";
            // 
            // panelControls
            // 
            this->panelControls->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(240)), static_cast<System::Int32>(static_cast<System::Byte>(240)),
                static_cast<System::Int32>(static_cast<System::Byte>(240)));
            this->panelControls->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->panelControls->Controls->Add(this->btnRun);
            this->panelControls->Controls->Add(this->btnPlot);
            this->panelControls->Controls->Add(this->btnSave);
            this->panelControls->Controls->Add(this->btnOpen);
            this->panelControls->Controls->Add(this->btnClear);
            this->panelControls->Controls->Add(this->btnHelp);
            this->panelControls->Controls->Add(this->btnAbout);
            this->panelControls->Location = System::Drawing::Point(340, 460);
            this->panelControls->Name = L"panelControls";
            this->panelControls->Size = System::Drawing::Size(600, 260);
            this->panelControls->TabIndex = 13;
            // 
            // btnRun
            // 
            this->btnRun->BackColor = System::Drawing::Color::DarkGreen;
            this->btnRun->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnRun->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnRun->ForeColor = System::Drawing::Color::White;
            this->btnRun->Location = System::Drawing::Point(20, 20);
            this->btnRun->Name = L"btnRun";
            this->btnRun->Size = System::Drawing::Size(180, 35);
            this->btnRun->TabIndex = 3;
            this->btnRun->Text = L"Запуск DE";
            this->btnRun->UseVisualStyleBackColor = false;
            this->btnRun->Click += gcnew System::EventHandler(this, &MyForm::btnRun_Click);
            // 
            // btnPlot
            // 
            this->btnPlot->BackColor = System::Drawing::Color::RoyalBlue;
            this->btnPlot->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnPlot->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnPlot->ForeColor = System::Drawing::Color::White;
            this->btnPlot->Location = System::Drawing::Point(210, 20);
            this->btnPlot->Name = L"btnPlot";
            this->btnPlot->Size = System::Drawing::Size(180, 35);
            this->btnPlot->TabIndex = 4;
            this->btnPlot->Text = L"График функции";
            this->btnPlot->UseVisualStyleBackColor = false;
            this->btnPlot->Click += gcnew System::EventHandler(this, &MyForm::btnPlot_Click);
            // 
            // btnSave
            // 
            this->btnSave->BackColor = System::Drawing::Color::DarkOrange;
            this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnSave->ForeColor = System::Drawing::Color::White;
            this->btnSave->Location = System::Drawing::Point(400, 20);
            this->btnSave->Name = L"btnSave";
            this->btnSave->Size = System::Drawing::Size(180, 35);
            this->btnSave->TabIndex = 5;
            this->btnSave->Text = L"Сохранить";
            this->btnSave->UseVisualStyleBackColor = false;
            this->btnSave->Click += gcnew System::EventHandler(this, &MyForm::btnSave_Click);
            // 
            // btnOpen
            // 
            this->btnOpen->BackColor = System::Drawing::Color::DarkSlateBlue;
            this->btnOpen->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnOpen->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnOpen->ForeColor = System::Drawing::Color::White;
            this->btnOpen->Location = System::Drawing::Point(20, 70);
            this->btnOpen->Name = L"btnOpen";
            this->btnOpen->Size = System::Drawing::Size(180, 35);
            this->btnOpen->TabIndex = 6;
            this->btnOpen->Text = L"Открыть файлы";
            this->btnOpen->UseVisualStyleBackColor = false;
            this->btnOpen->Click += gcnew System::EventHandler(this, &MyForm::btnOpen_Click);
            // 
            // btnClear
            // 
            this->btnClear->BackColor = System::Drawing::Color::Gray;
            this->btnClear->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnClear->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnClear->ForeColor = System::Drawing::Color::White;
            this->btnClear->Location = System::Drawing::Point(210, 70);
            this->btnClear->Name = L"btnClear";
            this->btnClear->Size = System::Drawing::Size(180, 35);
            this->btnClear->TabIndex = 7;
            this->btnClear->Text = L"Очистить";
            this->btnClear->UseVisualStyleBackColor = false;
            this->btnClear->Click += gcnew System::EventHandler(this, &MyForm::btnClear_Click);
            // 
            // btnHelp
            // 
            this->btnHelp->BackColor = System::Drawing::Color::DarkCyan;
            this->btnHelp->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
          
            this->btnHelp->ForeColor = System::Drawing::Color::White;
            this->btnHelp->Location = System::Drawing::Point(400, 70);
            this->btnHelp->Name = L"btnHelp";
            this->btnHelp->Size = System::Drawing::Size(180, 35);
            this->btnHelp->TabIndex = 8;
            this->btnHelp->Text = L"Справка";
            this->btnHelp->UseVisualStyleBackColor = false;
            this->btnHelp->Click += gcnew System::EventHandler(this, &MyForm::btnHelp_Click);
            // 
            // btnAbout
            // 
            this->btnAbout->BackColor = System::Drawing::Color::Purple;
            this->btnAbout->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnAbout->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->btnAbout->ForeColor = System::Drawing::Color::White;
            this->btnAbout->Location = System::Drawing::Point(20, 120);
            this->btnAbout->Name = L"btnAbout";
            this->btnAbout->Size = System::Drawing::Size(560, 35);
            this->btnAbout->TabIndex = 9;
            this->btnAbout->Text = L"О программе";
            this->btnAbout->UseVisualStyleBackColor = false;
            this->btnAbout->Click += gcnew System::EventHandler(this, &MyForm::btnAbout_Click);
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::White;
            this->ClientSize = System::Drawing::Size(952, 825); // Увеличенная высота с 805 до 825
            this->Controls->Add(this->panelControls);
            this->Controls->Add(this->labelStatus);
            this->Controls->Add(this->progressBar);
            this->Controls->Add(this->chart);
            this->Controls->Add(this->groupBoxResults);
            this->Controls->Add(this->groupBoxVariables);
            this->Controls->Add(this->labelTitle);
            this->Controls->Add(this->groupBoxParameters);
            this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->Margin = System::Windows::Forms::Padding(4);
            this->MaximizeBox = false;
            this->Name = L"MyForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"DE Optimizer - Дифференциальная эволюция";
            this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
            this->groupBoxParameters->ResumeLayout(false);
            this->groupBoxParameters->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numVariables))->EndInit();
            this->groupBoxVariables->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvVariables))->EndInit();
            this->groupBoxResults->ResumeLayout(false);
            this->groupBoxResults->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart))->EndInit();
            this->panelControls->ResumeLayout(false);
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion        // Инициализация переменных
        void InitializeVariables()
        {
            variableBounds = gcnew List<Dictionary<String^, double>^>();
            UpdateVariablesGrid();
        }

        // Обновление таблицы переменных
        void UpdateVariablesGrid()
        {
            int numVars = Decimal::ToInt32(numVariables->Value);
            dgvVariables->Rows->Clear();

            for (int i = 1; i <= numVars; i++)
            {
                array<String^>^ row = gcnew array<String^>{
                    String::Format("x{0}", i),
                        "-10,0",
                        "10,0"
                };
                dgvVariables->Rows->Add(row);
            }
        }

        // Получение границ переменных
        array<array<double>^>^ GetVariableBounds()
        {
            int numVars = Decimal::ToInt32(numVariables->Value);
            array<array<double>^>^ bounds = gcnew array<array<double>^>(numVars);

            for (int i = 0; i < numVars; i++)
            {
                bounds[i] = gcnew array<double>(2);
                bounds[i][0] = Convert::ToDouble(dgvVariables->Rows[i]->Cells[1]->Value);
                bounds[i][1] = Convert::ToDouble(dgvVariables->Rows[i]->Cells[2]->Value);
            }

            return bounds;
        }

        // Метод для вычисления целевой функции с произвольным количеством переменных
       // Метод для вычисления целевой функции с произвольным количеством переменных
        double ObjectiveFunction(array<double>^ variables)
        {
            try {
                std::string func = ConvertToStdString(tbFunction->Text);

                // Логирование для отладки
                std::cout << "\n=== ВЫЧИСЛЕНИЕ ФУНКЦИИ ===" << std::endl;
                std::cout << "Исходная функция: " << func << std::endl;
                std::cout << "Количество переменных: " << variables->Length << std::endl;

                std::map<std::string, double> varMap;

                // Добавляем все переменные x1, x2, x3, ...
                for (int i = 0; i < variables->Length; i++)
                {
                    std::string varName = "x" + std::to_string(i + 1);
                    varMap[varName] = variables[i];
                    std::cout << varName << " = " << variables[i] << std::endl;

                    // Также добавляем варианты с заглавной буквой
                    varMap["X" + std::to_string(i + 1)] = variables[i];
                }

                // Также добавляем x, y для обратной совместимости
                if (variables->Length >= 1) {
                    varMap["x"] = variables[0];
                    varMap["X"] = variables[0];
                }
                if (variables->Length >= 2) {
                    varMap["y"] = variables[1];
                    varMap["Y"] = variables[1];
                }

                // Добавляем константы
                varMap["pi"] = 3.14159265358979323846;
                varMap["PI"] = 3.14159265358979323846;
                varMap["e"] = 2.71828182845904523536;
                varMap["E"] = 2.71828182845904523536;

                try {
                    double result = MathParser::ParseAndCompute(func, varMap);
                    std::cout << "Результат вычисления: " << result << std::endl;
                    std::cout << "=== УСПЕШНО ===\n" << std::endl;
                    return result;
                }
                catch (const std::exception& e) {
                    String^ errorMsg = gcnew String(e.what());
                    std::cerr << "Ошибка вычисления: " << e.what() << std::endl;
                    throw gcnew System::ArgumentException("Ошибка вычисления функции: " + errorMsg);
                }
            }
            catch (Exception^ ex) {
                std::cerr << "Исключение в ObjectiveFunction: " << ConvertToStdString(ex->Message) << std::endl;
                throw gcnew System::ArgumentException("Ошибка в функции: " + ex->Message);
            }
        }

        // Преобразование String^ в std::string
        std::string ConvertToStdString(System::String^ managedString) {
            if (managedString == nullptr) {
                return "";
            }
            pin_ptr<const wchar_t> wch = PtrToStringChars(managedString);
            std::wstring ws(wch);
            return std::string(ws.begin(), ws.end());
        }

        // Нормализация выражения
        std::string NormalizeExpression(const std::string& input) {
            std::string normalized = input;
            std::regex functionPattern(R"(\b(sin|cos|tan|log|exp|sqrt)\b)");
            normalized = std::regex_replace(normalized, functionPattern, " $& ");
            std::regex operators(R"([\+\-\*/\^\(\)])");
            normalized = std::regex_replace(normalized, operators, " $& ");
            std::regex extraSpaces(R"(\s+)");
            normalized = std::regex_replace(normalized, extraSpaces, " ");

            if (!normalized.empty() && normalized.front() == ' ') {
                normalized.erase(0, 1);
            }
            if (!normalized.empty() && normalized.back() == ' ') {
                normalized.pop_back();
            }

            return normalized;
        }

        // Обновление статуса
        void UpdateStatus(String^ message)
        {
            labelStatus->Text = message;
            Application::DoEvents();
        }

        // Очистка результатов
        void ClearResults()
        {
            rtbResults->Clear();
            tbBestSolution->Clear();
            tbBestValue->Clear();
            chart->Series->Clear();
            progressBar->Value = 0;
            UpdateStatus("Готов к работе...");
        }

        // Построение графика функции (только для 1-2 переменных)
        void PlotFunction()
        {
            try {
                int numVars = Decimal::ToInt32(numVariables->Value);

                if (numVars > 2)
                {
                    MessageBox::Show("График можно построить только для 1-2 переменных.",
                        "Ограничение", MessageBoxButtons::OK, MessageBoxIcon::Information);
                    return;
                }

                String^ func = tbFunction->Text;
                chart->Series->Clear();

                if (numVars == 1)
                {
                    Series^ functionSeries = gcnew Series("Function");
                    functionSeries->ChartType = SeriesChartType::Line;
                    functionSeries->BorderWidth = 2;
                    functionSeries->Color = Drawing::Color::DarkGreen;

                    double xMin = -10, xMax = 10;
                    int steps = 100;

                    for (double x = xMin; x <= xMax; x += (xMax - xMin) / steps)
                    {
                        array<double>^ vars = gcnew array<double>{ x };
                        double y = ObjectiveFunction(vars);
                        functionSeries->Points->AddXY(x, y);
                    }

                    chart->Series->Add(functionSeries);
                    UpdateStatus("Построен график 2D функции");
                }
                else if (numVars == 2)
                {
                    double xMin = -5, xMax = 5, yMin = -5, yMax = 5;
                    int steps = 30;

                    for (double x = xMin; x <= xMax; x += (xMax - xMin) / steps)
                    {
                        Series^ functionSeries = gcnew Series("Function");
                        functionSeries->ChartType = SeriesChartType::Line;
                        functionSeries->BorderWidth = 1;
                        functionSeries->Color = Drawing::Color::FromArgb(100, 0, 150, 0);

                        for (double y = yMin; y <= yMax; y += (yMax - yMin) / steps)
                        {
                            array<double>^ vars = gcnew array<double>{ x, y };
                            double z = ObjectiveFunction(vars);
                            functionSeries->Points->AddXY(y, z);
                        }

                        chart->Series->Add(functionSeries);
                    }
                    UpdateStatus("Построен 3D график функции (проекция)");
                }
            }
            catch (...) {
                UpdateStatus("Ошибка при построении графика");
            }
        }

        // Алгоритм дифференциальной эволюции для произвольного количества переменных
        // Алгоритм дифференциальной эволюции для произвольного количества переменных
        void DifferentialEvolution(int popSize, double F, double CR, int maxIterations, double epsilon)
        {
            try
            {
                UpdateStatus("Инициализация популяции...");
                progressBar->Value = 10;

                // Получаем границы переменных
                array<array<double>^>^ bounds = GetVariableBounds();
                int numVars = bounds->Length;

                // Инициализация генератора случайных чисел
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_real_distribution<double> prob(0.0, 1.0);
                std::uniform_int_distribution<int> intDist(0, popSize - 1);

                // Инициализация популяции
                array<array<double>^>^ population = gcnew array<array<double>^>(popSize);
                array<double>^ fitness = gcnew array<double>(popSize);

                // Заполнение начальной популяции
                for (int i = 0; i < popSize; i++)
                {
                    population[i] = gcnew array<double>(numVars);

                    // Генерация случайных значений в заданных границах
                    for (int j = 0; j < numVars; j++)
                    {
                        std::uniform_real_distribution<double> varDist(bounds[j][0], bounds[j][1]);
                        population[i][j] = varDist(gen);
                    }

                    fitness[i] = ObjectiveFunction(population[i]);
                }

                // Начальный лучший результат
                int bestIdx = 0;
                for (int i = 1; i < popSize; i++)
                {
                    if (fitness[i] < fitness[bestIdx])
                    {
                        bestIdx = i;
                    }
                }

                // Подготовка графиков
                chart->Series->Clear();

                // Серия для истории лучших значений
                Series^ bestSeries = gcnew Series("Best Value");
                bestSeries->ChartType = SeriesChartType::Line;
                bestSeries->Color = Drawing::Color::Blue;
                bestSeries->BorderWidth = 3;
                bestSeries->LegendText = "Лучшее значение";
                chart->Series->Add(bestSeries);

                // Серия для средних значений популяции (для сравнения)
                Series^ avgSeries = gcnew Series("Average Value");
                avgSeries->ChartType = SeriesChartType::Line;
                avgSeries->Color = Drawing::Color::Green;
                avgSeries->BorderWidth = 2;
                avgSeries->LegendText = "Среднее значение";
                avgSeries->BorderDashStyle = System::Windows::Forms::DataVisualization::Charting::ChartDashStyle::Dash;
                chart->Series->Add(avgSeries);

                UpdateStatus("Запуск алгоритма DE...");
                progressBar->Value = 20;

                // Основной цикл алгоритма
                List<double>^ bestValuesHistory = gcnew List<double>();
                List<double>^ avgValuesHistory = gcnew List<double>();

                String^ logText = "=== Запуск дифференциальной эволюции ===\n";
                logText += String::Format("Популяция: {0}, F: {1:F2}, CR: {2:F2}\n", popSize, F, CR);
                logText += String::Format("Переменных: {0}, Макс. итераций: {1}\n\n", numVars, maxIterations);
                rtbResults->Text = logText;

                for (int iteration = 0; iteration < maxIterations; iteration++)
                {
                    // Для каждой особи в популяции
                    for (int i = 0; i < popSize; i++)
                    {
                        // Выбор трех различных случайных индексов
                        int r1, r2, r3;
                        do { r1 = intDist(gen); } while (r1 == i);
                        do { r2 = intDist(gen); } while (r2 == i || r2 == r1);
                        do { r3 = intDist(gen); } while (r3 == i || r3 == r1 || r3 == r2);

                        // Создание пробного вектора
                        array<double>^ trialVector = gcnew array<double>(numVars);

                        for (int j = 0; j < numVars; j++)
                        {
                            // Мутация
                            double v = population[r1][j] + F * (population[r2][j] - population[r3][j]);

                            // Кроссовер
                            if (prob(gen) < CR)
                            {
                                trialVector[j] = v;
                            }
                            else
                            {
                                trialVector[j] = population[i][j];
                            }

                            // Проверка границ
                            if (trialVector[j] < bounds[j][0]) trialVector[j] = bounds[j][0];
                            if (trialVector[j] > bounds[j][1]) trialVector[j] = bounds[j][1];
                        }

                        // Оценка пробного вектора
                        double trialFitness = ObjectiveFunction(trialVector);

                        // Отбор
                        if (trialFitness < fitness[i])
                        {
                            Array::Copy(trialVector, population[i], numVars);
                            fitness[i] = trialFitness;
                        }
                    }

                    // Обновление лучшего решения
                    for (int i = 0; i < popSize; i++)
                    {
                        if (fitness[i] < fitness[bestIdx])
                        {
                            bestIdx = i;
                        }
                    }

                    // Вычисление среднего значения популяции
                    double sum = 0;
                    for (int i = 0; i < popSize; i++)
                    {
                        sum += fitness[i];
                    }
                    double avgFitness = sum / popSize;

                    // Сохранение значений для графика
                    bestValuesHistory->Add(fitness[bestIdx]);
                    avgValuesHistory->Add(avgFitness);

                    // Добавление точек на график (каждые 50 итераций для производительности)
                    if (iteration % 50 == 0 || iteration < 10 || iteration == maxIterations - 1)
                    {
                        bestSeries->Points->AddXY(iteration, fitness[bestIdx]);
                        avgSeries->Points->AddXY(iteration, avgFitness);
                    }

                    // Обновление прогресса
                    int progress = 20 + (int)((double)iteration / maxIterations * 70);
                    progressBar->Value = progress;

                    // Обновление интерфейса каждые 100 итераций
                    if (iteration % 100 == 0 || iteration < 10)
                    {
                        UpdateStatus(String::Format("Итерация {0}/{1}, Лучшее значение: {2:F6}, Среднее: {3:F6}",
                            iteration, maxIterations, fitness[bestIdx], avgFitness));

                        // Обновление графика в реальном времени
                        chart->Refresh();
                        Application::DoEvents();
                    }

                    // Проверка критерия остановки
                    if (fitness[bestIdx] < epsilon)
                    {
                        logText = rtbResults->Text;
                        logText += String::Format("\n✓ Достигнута точность {0} на итерации {1}\n",
                            epsilon, iteration + 1);
                        rtbResults->Text = logText;
                        break;
                    }
                }

                // Настройка отображения графика
                chart->ChartAreas[0]->AxisX->Title = "Итерация";
                chart->ChartAreas[0]->AxisY->Title = "Значение функции";
                chart->ChartAreas[0]->AxisX->LabelStyle->Format = "N0";
                chart->ChartAreas[0]->AxisY->LabelStyle->Format = "F2";

                // Добавляем легенду
                chart->Legends->Clear();
                System::Windows::Forms::DataVisualization::Charting::Legend^ legend =
                    gcnew System::Windows::Forms::DataVisualization::Charting::Legend();
                legend->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
                chart->Legends->Add(legend);

                // Форматирование лучшего решения
                String^ bestSolutionText = "";
                for (int i = 0; i < numVars; i++)
                {
                    bestSolutionText += String::Format("x{0} = {1:F6}", i + 1, population[bestIdx][i]);
                    if (i < numVars - 1) bestSolutionText += ", ";
                }

                // Вывод результатов в текстовое поле
                logText = rtbResults->Text;
                logText += "\n=== РЕЗУЛЬТАТЫ ОПТИМИЗАЦИИ ===\n\n";
                logText += String::Format("Лучшее решение найдено за {0} итераций\n", bestValuesHistory->Count);
                logText += String::Format("Лучший индекс в популяции: {0}\n", bestIdx + 1);
                logText += String::Format("Вектор X: [{0}]\n", bestSolutionText);
                logText += String::Format("f(X) = {0:F10}\n\n", fitness[bestIdx]);

                // Статистика
                double minFitness = fitness[0];
                double maxFitness = fitness[0];
                double totalFitness = 0;

                for (int i = 0; i < popSize; i++)
                {
                    if (fitness[i] < minFitness) minFitness = fitness[i];
                    if (fitness[i] > maxFitness) maxFitness = fitness[i];
                    totalFitness += fitness[i];
                }

                logText += "Статистика финальной популяции:\n";
                logText += String::Format("Минимум: {0:F6}\n", minFitness);
                logText += String::Format("Максимум: {0:F6}\n", maxFitness);
                logText += String::Format("Среднее: {0:F6}\n", totalFitness / popSize);
                logText += String::Format("Разброс: {0:F6}\n\n", maxFitness - minFitness);

                logText += "История лучших значений:\n";
                for (int i = 0; i < bestValuesHistory->Count; i += 500)  // Показываем каждые 500 итераций
                {
                    if (i < bestValuesHistory->Count)
                    {
                        logText += String::Format("Итер. {0}: {1:F6}\n", i + 1, bestValuesHistory[i]);
                    }
                }

                if (bestValuesHistory->Count > 500)
                {
                    logText += String::Format("...\nИтер. {0}: {1:F6}\n",
                        bestValuesHistory->Count, bestValuesHistory[bestValuesHistory->Count - 1]);
                }

                rtbResults->Text = logText;
                rtbResults->ScrollToCaret();

                // Обновление полей лучшего решения
                tbBestSolution->Text = bestSolutionText;
                tbBestValue->Text = fitness[bestIdx].ToString("F10");

                progressBar->Value = 100;
                UpdateStatus("Оптимизация завершена успешно!");

            }
            catch (Exception^ ex)
            {
                UpdateStatus("Ошибка при выполнении алгоритма");
                MessageBox::Show("Ошибка при выполнении алгоритма: " + ex->Message,
                    "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

    private:
        System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e);
        System::Void numVariables_ValueChanged(System::Object^ sender, System::EventArgs^ e);
        System::Void btnUpdateVariables_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnRun_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnPlot_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnOpen_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnHelp_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void btnAbout_Click(System::Object^ sender, System::EventArgs^ e);
    };
}