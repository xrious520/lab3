#include "departmrntview.h"
#include "ui_departmrntview.h"

DepartmrntView::DepartmrntView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmrntView)
{
    ui->setupUi(this);
}

DepartmrntView::~DepartmrntView()
{
    delete ui;
}
