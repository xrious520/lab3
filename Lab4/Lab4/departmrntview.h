#ifndef DEPARTMRNTVIEW_H
#define DEPARTMRNTVIEW_H

#include <QWidget>

namespace Ui {
class DepartmrntView;
}

class DepartmrntView : public QWidget
{
    Q_OBJECT

public:
    explicit DepartmrntView(QWidget *parent = nullptr);
    ~DepartmrntView();

private:
    Ui::DepartmrntView *ui;
};

#endif // DEPARTMRNTVIEW_H
