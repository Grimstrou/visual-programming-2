#ifndef DATASTORAGE_H
#define DATASTORAGE_H

#include <QString>

#include "models/user.h"
#include "models/diarymodel.h"

class DataStorage
{
public:
    static bool saveUser(const User &user,
                         const DiaryModel &diary,
                         const QString &filePath);

    static bool loadUser(User &user,
                         DiaryModel &diary,
                         const QString &filePath);
};

#endif 
