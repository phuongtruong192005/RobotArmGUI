#pragma once
#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class MainForm : public Form
{
private:
    Button^ btnConnect;
    Button^ btnHome;
    Button^ btnStop;
    Button^ btnDetectObject;
    Button^ btnMoveToObject;
    Button^ btnPick;
    Button^ btnPlace;
    Button^ btnRunAuto;

    Label^ lblStatus;
    Label^ lblObjectX;
    Label^ lblObjectY;
    Label^ lblObjectZ;
    Label^ lblObjectDetected;
    Label^ lblCurrentStep;

    TextBox^ txtLog;

    double objectX;
    double objectY;
    double objectZ;
    bool objectDetected;

public:
    MainForm()
    {
        objectX = 0;
        objectY = 0;
        objectZ = 0;
        objectDetected = false;

        InitializeComponent();
    }

private:
    void InitializeComponent()
    {
        this->Text = "Robot Arm Control GUI";
        this->Size = Drawing::Size(950, 600);
        this->StartPosition = FormStartPosition::CenterScreen;

        // =========================
        // System status
        // =========================
        lblStatus = gcnew Label();
        lblStatus->Text = "Status: Disconnected";
        lblStatus->Location = Point(20, 20);
        lblStatus->Size = Drawing::Size(300, 30);

        btnConnect = gcnew Button();
        btnConnect->Text = "Connect";
        btnConnect->Location = Point(20, 60);
        btnConnect->Size = Drawing::Size(120, 40);
        btnConnect->Click += gcnew EventHandler(this, &MainForm::btnConnect_Click);

        btnHome = gcnew Button();
        btnHome->Text = "Home";
        btnHome->Location = Point(160, 60);
        btnHome->Size = Drawing::Size(120, 40);
        btnHome->Click += gcnew EventHandler(this, &MainForm::btnHome_Click);

        btnStop = gcnew Button();
        btnStop->Text = "STOP";
        btnStop->Location = Point(760, 30);
        btnStop->Size = Drawing::Size(130, 60);
        btnStop->BackColor = Color::Red;
        btnStop->ForeColor = Color::White;
        btnStop->Font = gcnew Drawing::Font("Arial", 14, FontStyle::Bold);
        btnStop->Click += gcnew EventHandler(this, &MainForm::btnStop_Click);

        // =========================
        // Object sensor group
        // =========================
        GroupBox^ gbSensor = gcnew GroupBox();
        gbSensor->Text = "Object Sensor";
        gbSensor->Location = Point(20, 130);
        gbSensor->Size = Drawing::Size(330, 210);

        lblObjectDetected = gcnew Label();
        lblObjectDetected->Text = "Detected: No";
        lblObjectDetected->Location = Point(20, 35);
        lblObjectDetected->Size = Drawing::Size(250, 25);

        lblObjectX = gcnew Label();
        lblObjectX->Text = "Object X: 0.0 mm";
        lblObjectX->Location = Point(20, 65);
        lblObjectX->Size = Drawing::Size(250, 25);

        lblObjectY = gcnew Label();
        lblObjectY->Text = "Object Y: 0.0 mm";
        lblObjectY->Location = Point(20, 95);
        lblObjectY->Size = Drawing::Size(250, 25);

        lblObjectZ = gcnew Label();
        lblObjectZ->Text = "Object Z: 0.0 mm";
        lblObjectZ->Location = Point(20, 125);
        lblObjectZ->Size = Drawing::Size(250, 25);

        btnDetectObject = gcnew Button();
        btnDetectObject->Text = "Detect Object";
        btnDetectObject->Location = Point(20, 160);
        btnDetectObject->Size = Drawing::Size(130, 35);
        btnDetectObject->Click += gcnew EventHandler(this, &MainForm::btnDetectObject_Click);

        gbSensor->Controls->Add(lblObjectDetected);
        gbSensor->Controls->Add(lblObjectX);
        gbSensor->Controls->Add(lblObjectY);
        gbSensor->Controls->Add(lblObjectZ);
        gbSensor->Controls->Add(btnDetectObject);

        // =========================
        // Auto control group
        // =========================
        GroupBox^ gbAuto = gcnew GroupBox();
        gbAuto->Text = "Auto Pick and Place";
        gbAuto->Location = Point(380, 130);
        gbAuto->Size = Drawing::Size(330, 210);

        lblCurrentStep = gcnew Label();
        lblCurrentStep->Text = "Current step: Ready";
        lblCurrentStep->Location = Point(20, 35);
        lblCurrentStep->Size = Drawing::Size(280, 25);

        btnMoveToObject = gcnew Button();
        btnMoveToObject->Text = "Move To Object";
        btnMoveToObject->Location = Point(20, 70);
        btnMoveToObject->Size = Drawing::Size(140, 35);
        btnMoveToObject->Click += gcnew EventHandler(this, &MainForm::btnMoveToObject_Click);

        btnPick = gcnew Button();
        btnPick->Text = "Pick";
        btnPick->Location = Point(180, 70);
        btnPick->Size = Drawing::Size(100, 35);
        btnPick->Click += gcnew EventHandler(this, &MainForm::btnPick_Click);

        btnPlace = gcnew Button();
        btnPlace->Text = "Place";
        btnPlace->Location = Point(180, 115);
        btnPlace->Size = Drawing::Size(100, 35);
        btnPlace->Click += gcnew EventHandler(this, &MainForm::btnPlace_Click);

        btnRunAuto = gcnew Button();
        btnRunAuto->Text = "Run Auto Cycle";
        btnRunAuto->Location = Point(20, 160);
        btnRunAuto->Size = Drawing::Size(260, 35);
        btnRunAuto->Click += gcnew EventHandler(this, &MainForm::btnRunAuto_Click);

        gbAuto->Controls->Add(lblCurrentStep);
        gbAuto->Controls->Add(btnMoveToObject);
        gbAuto->Controls->Add(btnPick);
        gbAuto->Controls->Add(btnPlace);
        gbAuto->Controls->Add(btnRunAuto);

        // =========================
        // Log box
        // =========================
        txtLog = gcnew TextBox();
        txtLog->Location = Point(20, 370);
        txtLog->Size = Drawing::Size(870, 150);
        txtLog->Multiline = true;
        txtLog->ScrollBars = ScrollBars::Vertical;
        txtLog->ReadOnly = true;

        this->Controls->Add(lblStatus);
        this->Controls->Add(btnConnect);
        this->Controls->Add(btnHome);
        this->Controls->Add(btnStop);
        this->Controls->Add(gbSensor);
        this->Controls->Add(gbAuto);
        this->Controls->Add(txtLog);
    }

    void AddLog(String^ message)
    {
        String^ time = DateTime::Now.ToString("HH:mm:ss");
        txtLog->AppendText("[" + time + "] " + message + Environment::NewLine);
    }

private:
    void btnConnect_Click(Object^ sender, EventArgs^ e)
    {
        lblStatus->Text = "Status: Connected";
        AddLog("Robot connected.");

        // Sau này bạn sẽ gọi hàm kết nối robot thật ở đây.
        // Ví dụ: robot.Connect();
    }

    void btnHome_Click(Object^ sender, EventArgs^ e)
    {
        lblCurrentStep->Text = "Current step: Homing";
        AddLog("Home command sent.");

        // Sau này gọi hàm robot về gốc ở đây.
        // Ví dụ: robot.Home();
    }

    void btnStop_Click(Object^ sender, EventArgs^ e)
    {
        lblCurrentStep->Text = "Current step: Stopped";
        AddLog("STOP command sent.");

        // Sau này gọi hàm dừng robot ở đây.
        // Ví dụ: robot.Stop();
    }

    void btnDetectObject_Click(Object^ sender, EventArgs^ e)
    {
        // Đây là dữ liệu giả để test giao diện.
        // Sau này thay bằng dữ liệu cảm biến thật.
        objectX = 120.0;
        objectY = 80.0;
        objectZ = 30.0;
        objectDetected = true;

        lblObjectDetected->Text = "Detected: Yes";
        lblObjectX->Text = "Object X: " + objectX.ToString("F2") + " mm";
        lblObjectY->Text = "Object Y: " + objectY.ToString("F2") + " mm";
        lblObjectZ->Text = "Object Z: " + objectZ.ToString("F2") + " mm";

        AddLog("Object detected.");
    }

    void btnMoveToObject_Click(Object^ sender, EventArgs^ e)
    {
        if (!objectDetected)
        {
            AddLog("Cannot move: object not detected.");
            return;
        }

        lblCurrentStep->Text = "Current step: Moving to object";
        AddLog("Move to object command sent.");

        // Sau này gọi hàm điều khiển robot ở đây.
        // Ví dụ: robot.MoveToObject(objectX, objectY, objectZ);
    }

    void btnPick_Click(Object^ sender, EventArgs^ e)
    {
        lblCurrentStep->Text = "Current step: Picking";
        AddLog("Pick command sent.");

        // Ví dụ sau này: robot.Pick();
    }

    void btnPlace_Click(Object^ sender, EventArgs^ e)
    {
        lblCurrentStep->Text = "Current step: Placing";
        AddLog("Place command sent.");

        // Ví dụ sau này: robot.Place();
    }

    void btnRunAuto_Click(Object^ sender, EventArgs^ e)
    {
        lblCurrentStep->Text = "Current step: Auto cycle running";

        AddLog("Auto cycle started.");
        AddLog("Detect object.");

        objectX = 120.0;
        objectY = 80.0;
        objectZ = 30.0;
        objectDetected = true;

        lblObjectDetected->Text = "Detected: Yes";
        lblObjectX->Text = "Object X: " + objectX.ToString("F2") + " mm";
        lblObjectY->Text = "Object Y: " + objectY.ToString("F2") + " mm";
        lblObjectZ->Text = "Object Z: " + objectZ.ToString("F2") + " mm";

        AddLog("Move to object.");
        AddLog("Pick object.");
        AddLog("Place object.");
        AddLog("Auto cycle finished.");

        lblCurrentStep->Text = "Current step: Finished";
    }
};