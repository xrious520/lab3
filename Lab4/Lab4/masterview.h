#ifndef MASTERVIEW_H
#define MASTERVIEW_H
#include"welcomview.h"
#include"loginview.h"
#include"doctorview.h"
#include"departmrntview.h"
#include"patienteditview.h"
#include"patientview.h"
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MasterView;
}
QT_END_NAMESPACE

class MasterView : public QWidget
{
    Q_OBJECT

public:
    MasterView(QWidget *parent = nullptr);
    ~MasterView();
public slots:
    void goLoginView();
    void goWelcomeView();
    void goDoctorView();
    void goDepartmentView();
    void goPatientView();
    void goPatientEditView(int rowNo);
    void goPreviousView();
private slots:
    void on_Btback_clicked();

    void on_stackedWidget_currentChanged(int arg1);

    void on_btlogout_clicked();

private:
    Ui::MasterView *ui;
    void pushWidgetToStackView(QWidget *widget);
    WelcomView *welcomview;
    LoginView *loginView;
    DoctorView *doctorView;
    DepartmrntView *departmentView;
    PatientEditView *patientEditView;
    PatientView *patientView;

};
#endif // MASTERVIEW_H
