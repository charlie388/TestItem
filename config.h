#ifndef CONFIG_H
#define CONFIG_H

#include <QString>

#define CFG_FILE  "/cfg/config.ini"

class Config
{
public:
    Config();

public:
    QString getCfgValue(QString group, QString key);
    void    setCfgValue(QString group, QString key, QString value);

private:
    void creatDefaultCfg();

private:
    QString  filePath;
};

#endif // CONFIG_H
