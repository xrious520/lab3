#include "welcomview.h"
#include "ui_welcomview.h"

WelcomView::WelcomView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomView)
{
    ui->setupUi(this);
}

WelcomView::~WelcomView()
{
    delete ui;
}

void WelcomView::on_BtDepartment_clicked()
{
    emit goDepartmentView();
}


void WelcomView::on_Btdoctor_clicked()
{
    emit goDoctorView();
}


void WelcomView::on_BtPatient_clicked()
{
    emit goPatientView();
}

