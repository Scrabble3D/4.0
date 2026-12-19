#pragma once

#include <QObject>
#include <QVariant>
#include <QPoint>

namespace LetterState {
    Q_NAMESPACE
    enum State {lsEmpty,    //no letter placed
                lsBag,      //in bag
                lsRack,     //on rack, can be changed or dragged
                lsDragging, //needed for removing a letter from board by calling in Pieces.DoUpdate
                lsChange,   //on rack, marked for change, can't be dragged
                lsBoard,    //on board, currently placed, can be dragged
                lsPlaced};  //on board placed, can't be dragged
    Q_ENUM_NS(State)
}


class Point3D
{
public:
    constexpr Point3D() noexcept
        : mx(0), my(0), mz(0) {};
    constexpr Point3D(int x, int y, int z) noexcept
        : mx(x), my(y), mz(z) {}
    constexpr inline int x() const noexcept { return mx; };
    constexpr inline int y() const noexcept { return my; };
    constexpr inline int z() const noexcept { return mz; };
    constexpr inline void setX(int x) noexcept { mx = x; };
    constexpr inline void setY(int y) noexcept { my = y; };
    constexpr inline void setZ(int z) noexcept { mz = z; };

private:
    int mx;
    int my;
    int mz;
};

//Q_GLOBAL_STATIC(QList<QString>, replaceBy);
inline QMap<QString, QString> replaceLetter;

inline QString replaceAllLetters(QString sWord) {
    QString sResult = "";
    for (int i=0; i<sWord.length(); i++)
        sResult += replaceLetter.value(sWord[i], sWord[i]);
    return sResult;
}

struct Letter
{
    QString What = QString(QChar::Null);
    unsigned int Value = 0;
    bool IsJoker = false;
    bool IsRandom = false;
    bool IsExchange = false;
    unsigned int When = 0;
    unsigned int Who = 0;
    unsigned int RackPos = 0;
    unsigned int Where = 0;
    Point3D Point = Point3D(0,0,0);
    LetterState::State State = LetterState::lsEmpty;

    QVariantList toVariant()
    {
        QVariantList aList;
        aList.append(What);
        aList.append(Value);
        aList.append(IsJoker);
        aList.append(IsRandom);
        aList.append(When);
        aList.append(Who);
        aList.append(RackPos);
        aList.append(Where);
        aList.append(Point.x());
        aList.append(Point.y());
        aList.append(Point.z());
        aList.append(State);
        return aList;
    };
    bool fromString(const QStringList &aList) {
        if (aList.count() != 12)
            return false;

        Letter parsed;
        parsed.What = aList[0];
        bool ok = false;
        parsed.Value = aList[1].toUInt(&ok);
        if (!ok) return false;
        if (aList[2] != "true" && aList[2] != "false") return false;
        parsed.IsJoker = aList[2] == "true";
        if (aList[3] != "true" && aList[3] != "false") return false;
        parsed.IsRandom = aList[3] == "true";
        parsed.When = aList[4].toUInt(&ok);
        if (!ok) return false;
        parsed.Who = aList[5].toUInt(&ok);
        if (!ok) return false;
        parsed.RackPos = aList[6].toUInt(&ok);
        if (!ok) return false;
        parsed.Where = aList[7].toUInt(&ok);
        if (!ok) return false;

        const int x = aList[8].toInt(&ok);
        if (!ok) return false;
        const int y = aList[9].toInt(&ok);
        if (!ok) return false;
        const int z = aList[10].toInt(&ok);
        if (!ok) return false;
        parsed.Point = Point3D(x, y, z);

        const int state = aList[11].toInt(&ok);
        if (!ok || state < LetterState::lsEmpty || state > LetterState::lsPlaced)
            return false;
        parsed.State = static_cast<LetterState::State>(state);
        *this = parsed;
        return true;
    }
    bool IsEmpty()
    {
        bool aResult = true;
        aResult &= What == QString(QChar::Null);
        aResult &= Value == 0;
        aResult &= IsJoker == false;
        aResult &= IsRandom == false;
        aResult &= When == 0;
        aResult &= Who == 0;
        aResult &= RackPos == 0;
        aResult &= Where == 0;
        aResult &= Point.x() == 0;
        aResult &= Point.y() == 0;
        aResult &= Point.z() == 0;
        aResult &= State == LetterState::lsEmpty;
        return aResult;
    }

};
const QString JokerChar = "?";
const Letter EmptyLetter = {QString(QChar::Null), 0,
                            false, false, false,
                            0, 0, 0, 0, Point3D(0,0,0),
                            LetterState::lsEmpty};

//Q_DECLARE_METATYPE(Letter);
