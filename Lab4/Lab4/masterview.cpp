
#include "masterview.h"
#include "ui_masterview.h"
#include "loginview.h"
#include "welcomview.h"
#include "doctorview.h"
#include "departmrntview.h"
#include "patientview.h"
#include "patienteditview.h"
#include "idatabase.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    goLoginView();
    IDatabase::getInstance();
}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::goLoginView()
{
    loginView = new LoginView(this);
    pushWidgetToStackView(loginView);
    connect(loginView,SIGNAL(loginSuccess()),this,SLOT(goWelcomeView()));
}

void MasterView::goWelcomeView()
{
    welcomview = new WelcomView(this);
    pushWidgetToStackView(welcomview);

    connect(welcomview,SIGNAL(goDoctorView()),this,SLOT(goDoctorView()));
    connect(welcomview,SIGNAL(goPatientView()),this,SLOT(goPatientView()));
    connect(welcomview,SIGNAL(goDepartmentView()),this,SLOT(goDepartmentView()));
}

void MasterView::goDoctorView()
{
    doctorView = new DoctorView(this);
    pushWidgetToStackView(doctorView);
}

void MasterView::goDepartmentView()
{

    departmentView = new DepartmrntView(this);
    pushWidgetToStackView(departmentView);
}

void MasterView::goPatientView()
{
    patientView = new PatientView(this);
    pushWidgetToStackView(patientView);

    connect(patientView,SIGNAL(goPatientEditView(int)),this,SLOT(goPatientEditView(int)));
}

void MasterView::goPatientEditView(int rowNo)
{
    patientEditView = new PatientEditView(this,rowNo);
    pushWidgetToStackView(patientEditView);

     connect(patientEditView,SIGNAL(goPreviousView()),this,SLOT(goPreviousView()));
}


void MasterView::goPreviousView()
{
    int count = ui->stackedWidget->count();

    if(count > 1){
        ui->stackedWidget->setCurrentIndex(count - 2);
        ui->lableTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());

        QWidget *widget = ui->stackedWidget->widget(count - 1);
        ui->stackedWidget->removeWidget(widget);
        delete widget;
    }
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    ui->stackedWidget->addWidget(widget);
    int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count - 1);
    ui->lableTitle->setText(widget->windowTitle());
}

void MasterView::on_Btback_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    int count = ui->stackedWidget->count();
    QString title = ui->stackedWidget->currentWidget()->windowTitle();


    ui->btlogout->setEnabled(title == "欢迎");


    if (title == "欢迎") {
        ui->Btback->setEnabled(false);
    } else {
        ui->Btback->setEnabled(count > 1);
    }
}


void MasterView::on_btlogout_clicked()
{
    ui->btlogout->setEnabled(false);
    ui->Btback->setEnabled(true);
}
