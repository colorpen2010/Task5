#include <Windows.h>
using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Globalization;

public ref class CalculatorForm : Form
{
private:
    Label^ label1;
    Label^ label2;
    TextBox^ textbox1;
    Button^ button1;
    Button^ button2;
    Button^ button3;
    Button^ button4;
    Button^ button5;
    Button^ button6;
    double firstNumber;
    String^ operation;

public:
    CalculatorForm()
    {
        InitializeComponent();
        this->Load += gcnew EventHandler(this, &CalculatorForm::Form_Load);
    }

private:
    void InitializeComponent()
    {
        this->Text = "SmallCalc";
        this->ClientSize = Drawing::Size(270, 230);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        this->MaximizeBox = false;
        this->StartPosition = FormStartPosition::CenterScreen;

        label2 = gcnew Label();
        label2->Text = "0";
        label2->Location = Point(18, 18);
        label2->AutoSize = true;
        this->Controls->Add(label2);

        label1 = gcnew Label();
        label1->Text = "";
        label1->Location = Point(210, 18);
        label1->AutoSize = true;
        this->Controls->Add(label1);

        textbox1 = gcnew TextBox();
        textbox1->Location = Point(18, 45);
        textbox1->Size = Drawing::Size(224, 23);
        textbox1->TextAlign = HorizontalAlignment::Right;
        this->Controls->Add(textbox1);

        button1 = MakeButton("*", 18, 92);
        button2 = MakeButton("/", 74, 92);
        button3 = MakeButton("+", 130, 92);
        button4 = MakeButton("-", 186, 92);
        button5 = MakeButton("=", 130, 148);
        button6 = MakeButton("C", 186, 148);

        button1->Click += gcnew EventHandler(this, &CalculatorForm::Button1_Click);
        button2->Click += gcnew EventHandler(this, &CalculatorForm::Button2_Click);
        button3->Click += gcnew EventHandler(this, &CalculatorForm::Button3_Click);
        button4->Click += gcnew EventHandler(this, &CalculatorForm::Button4_Click);
        button5->Click += gcnew EventHandler(this, &CalculatorForm::Button5_Click);
        button6->Click += gcnew EventHandler(this, &CalculatorForm::Button6_Click);
    }

    Button^ MakeButton(String^ title, int x, int y)
    {
        Button^ button = gcnew Button();
        button->Text = title;
        button->Location = Point(x, y);
        button->Size = Drawing::Size(46, 44);
        this->Controls->Add(button);
        return button;
    }

    void Form_Load(Object^ sender, EventArgs^ e)
    {
        firstNumber = 0;
        operation = "";
        label2->Text = "0";
        label1->Text = "";
        textbox1->Clear();
        textbox1->Focus();
    }

    void ChooseOperation(String^ sign)
    {
        double number;
        if (!Double::TryParse(textbox1->Text, NumberStyles::Float, CultureInfo::CurrentCulture, number))
        {
            MessageBox::Show("Введите корректное число.", "Ошибка");
            textbox1->Focus();
            return;
        }
        firstNumber = number;
        operation = sign;
        label2->Text = firstNumber.ToString();
        label1->Text = sign;
        textbox1->Clear();
        textbox1->Focus();
    }

    void Button1_Click(Object^ sender, EventArgs^ e) { ChooseOperation("*"); }
    void Button2_Click(Object^ sender, EventArgs^ e) { ChooseOperation("/"); }
    void Button3_Click(Object^ sender, EventArgs^ e) { ChooseOperation("+"); }
    void Button4_Click(Object^ sender, EventArgs^ e) { ChooseOperation("-"); }

    void Button5_Click(Object^ sender, EventArgs^ e)
    {
        double secondNumber;
        if (operation == "")
        {
            MessageBox::Show("Сначала выберите операцию.", "Ошибка");
            return;
        }
        if (!Double::TryParse(textbox1->Text, NumberStyles::Float, CultureInfo::CurrentCulture, secondNumber))
        {
            MessageBox::Show("Введите корректное число.", "Ошибка");
            textbox1->Focus();
            return;
        }
        if (operation == "/" && secondNumber == 0)
        {
            MessageBox::Show("На ноль делить нельзя.", "Ошибка");
            textbox1->Focus();
            return;
        }
        double result = 0;
        if (operation == "*") result = firstNumber * secondNumber;
        if (operation == "/") result = firstNumber / secondNumber;
        if (operation == "+") result = firstNumber + secondNumber;
        if (operation == "-") result = firstNumber - secondNumber;
        textbox1->Text = result.ToString();
        label2->Text = firstNumber.ToString();
        label1->Text = operation;
        operation = "";
        textbox1->Focus();
    }

    void Button6_Click(Object^ sender, EventArgs^ e)
    {
        firstNumber = 0;
        operation = "";
        label2->Text = "0";
        label1->Text = "";
        textbox1->Clear();
        textbox1->Focus();
    }
};

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew CalculatorForm());
    return 0;
}




