#include "idatabase.h"

void IDatabase::initDatabase()
{
    database = QSqlDatabase::addDatabase("QSQLITE");
    QString aFile = "C:/Users/Liu13/Desktop/Lab4/Lab4/lab4a-sql.db";
    database.setDatabaseName(aFile);

    if(!database.open()){
        qDebug() << "failed to open database";
    }else
        qDebug()<< "open database is ok";
}

bool IDatabase::initPatientModel()
{
    patienttabMobel = new QSqlTableModel(this,database);
    patienttabMobel->setTable("patient");
    patienttabMobel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    patienttabMobel->setSort(patienttabMobel->fieldIndex("name"),Qt::AscendingOrder);
    if(!(patienttabMobel->select()))
        return false;

    thePatientSelection = new QItemSelectionModel(patienttabMobel);
    return true;
}

bool IDatabase::searchPatient(QString filter)
{
    patienttabMobel->setFilter(filter);
    return patienttabMobel->select();
}

bool IDatabase::deleteCurrentPatient()
{
    QModelIndex curIndex = thePatientSelection->currentIndex();
    patienttabMobel->removeRow(curIndex.row());
    patienttabMobel->submitAll();
    patienttabMobel->select();
    return true;
}

bool IDatabase::submitPatientEdit()
{
    return patienttabMobel->submitAll();
}

void IDatabase::revertPatientEdit()
{
    patienttabMobel->revertAll();
}

int IDatabase::addNewPatient()
{
    patienttabMobel->insertRow(patienttabMobel->rowCount(),QModelIndex());
    QModelIndex curIndex = patienttabMobel->index(patienttabMobel->rowCount() - 1,1);

    int curRecNo = curIndex.row();
    QSqlRecord curRec = patienttabMobel->record(curRecNo);
    curRec.setValue("CREATEDTIMESTAMP",QDateTime::currentDateTime().toString("yyyy-MM-dd"));
    curRec.setValue("ID",QUuid::createUuid().toString(QUuid::WithoutBraces));

    patienttabMobel->setRecord(curRecNo,curRec);

    return curIndex.row();
}

QString IDatabase::userLogin(QString userName, QString password)
{

    QSqlQuery query;
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();

    if(query.first() && query.value("username").isValid()){
        QString passwd = query.value("password").toString();
        if(passwd == password){
            return "loginOk";
        }else {
            qDebug() << "wrongPassword";
            return "wrongPassword";
        }
    }else {
        qDebug() <<"no such user";
        return "wrongUsername";
    }
}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    initDatabase();
}
