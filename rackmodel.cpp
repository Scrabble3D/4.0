#include "rackmodel.h"

rackmodel::rackmodel(QObject *parent)
    : QAbstractListModel(parent),
      m_lPieces(0)
{
    m_nRackSize = 0;
    m_nPlayerCount = 0;
    m_nActivePlayer = 0;
    m_nLocalPlayer = 0;
}

bool rackmodel::initialize(const int nPlayerCount, const int nRackSize)
{
    if (nPlayerCount <= 0 || nPlayerCount > 4 || nRackSize < 0 || nRackSize > 99) {
        qWarning() << "Invalid rack dimensions" << nPlayerCount << nRackSize;
        return false;
    }

    m_nPlayerCount = nPlayerCount;
    m_nActivePlayer = 0;
    m_nLocalPlayer = 0;
    m_nRackSize = nRackSize;

    beginResetModel();

    m_lPieces.clear();
    for (int i=0; i < m_nPlayerCount; i++) {
        QVector<Letter> aLetters;
        for (int j=0; j < m_nRackSize; j++)
            aLetters.append(EmptyLetter);
        m_lPieces.append(aLetters);
    }

    endResetModel();
    return true;
}

bool rackmodel::setLetter(const Letter aLetter, const bool bSilent, int nPlayer)
{
    if (nPlayer == -1)
        nPlayer = m_nActivePlayer;
    if (nPlayer < 0 || nPlayer >= m_lPieces.count())
        return false;
    if (aLetter.RackPos >= static_cast<unsigned int>(m_lPieces[nPlayer].count()))
        return false;

    const int nIndex = static_cast<int>(aLetter.RackPos);
    if (!bSilent) beginResetModel();
    m_lPieces[nPlayer][nIndex] = aLetter;
    if (!bSilent) endResetModel();
    return true;
}

bool rackmodel::placeLetter(const int index, const bool bVisible)
{
    if (m_nActivePlayer < 0 || m_nActivePlayer >= m_lPieces.count())
        return false;
    if (index < 0 || index >= m_lPieces[m_nActivePlayer].count())
        return false;

    if (bVisible) beginResetModel();
    m_lPieces[m_nActivePlayer][index] = EmptyLetter;
    if (bVisible) endResetModel();
    return true;
}

bool rackmodel::toggleExchangeFlag(const int index)
{
    if (m_nActivePlayer < 0 || m_nActivePlayer >= m_lPieces.count())
        return false;
    if (index < 0 || index >= m_lPieces[m_nActivePlayer].count())
        return false;

    m_lPieces[m_nActivePlayer][index].IsExchange = !m_lPieces[m_nActivePlayer][index].IsExchange;
    QModelIndex aIndex = this->index( index );
    emit dataChanged(aIndex, aIndex, { IsExchangeRole } );
    return true;
}

bool rackmodel::move(const uint fromIndex, const uint toIndex)
{
    if (m_nActivePlayer < 0 || m_nActivePlayer >= m_lPieces.count())
        return false;
    const uint rackSize = static_cast<uint>(m_lPieces[m_nActivePlayer].count());
    if (fromIndex >= rackSize || toIndex >= rackSize)
        return false;

    beginResetModel();
    m_lPieces[m_nActivePlayer][fromIndex].RackPos = toIndex;
    m_lPieces[m_nActivePlayer][toIndex].RackPos = fromIndex;
    m_lPieces[m_nActivePlayer].swapItemsAt(fromIndex, toIndex);
    endResetModel();
    return true;
}

Letter rackmodel::getLetter(const int nRackIndex, int nPlayer) const
{
    if (nPlayer == -1)
        nPlayer = m_nActivePlayer;

    if (nPlayer >= 0 && nPlayer < m_lPieces.count() &&
        nRackIndex >= 0 && nRackIndex < m_lPieces[nPlayer].count())
        return m_lPieces[nPlayer][nRackIndex];
    else {
#if defined(Q_OS_LINUX) && defined(QT_DEBUG)
        qWarning("Retrieving rack letter failed");
#endif
        return EmptyLetter;
    }
}

bool rackmodel::setActivePlayer(const int nPlayer)
{
    if (nPlayer < 0 || nPlayer >= m_lPieces.count()) {
#if defined(Q_OS_LINUX) && defined(QT_DEBUG)
        qWarning() << "Active player cannot be set" << nPlayer << m_nPlayerCount;
#endif
        return false;
    }

    beginResetModel();
    //update current player
    m_nActivePlayer = nPlayer;
    endResetModel();
    setInitialRack();
    return true;
}

bool rackmodel::setLocalPlayer(const int nPlayer)
{
    if (nPlayer < 0 || nPlayer >= m_lPieces.count()) {
#if defined(Q_OS_LINUX) && defined(QT_DEBUG)
        qWarning() << "Local player cannot be set" << nPlayer << m_nPlayerCount;
#endif
        return false;
    }

    if (nPlayer != m_nLocalPlayer) {
        beginResetModel();
        m_nLocalPlayer = nPlayer;
        endResetModel();
    }
    return true;
}

bool rackmodel::isRackEmpty()
{
    if (m_nActivePlayer < 0 || m_nActivePlayer >= m_lPieces.count())
        return true;

    Letter aLetter;
    for (int i = 0; i < m_nRackSize; i++) {
        aLetter = m_lPieces[m_nActivePlayer][i];
        if (!aLetter.IsEmpty())
            return false;
    }
    return true;
}

int rackmodel::exchangeNumber()
{
    if (m_nActivePlayer < 0 || m_nActivePlayer >= m_lPieces.count())
        return 0;

    int result = 0;
    Letter aLetter;
    for (int i = 0; i < m_nRackSize; i++) {
        aLetter = m_lPieces[m_nActivePlayer][i];
        if (aLetter.IsExchange)
            result++;
    }
    return result;
}

QHash<int, QByteArray> rackmodel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[WhatRole] = "what";
    roles[ValueRole] = "value";
    roles[IsJokerRole] = "isJoker";
    roles[IsRandomRole] = "isRandom";
    roles[IsExchangeRole] = "isExchange";
    roles[IsVisibleRole] = "isVisible";
    return roles;
}

QVariant rackmodel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || m_nLocalPlayer < 0 || m_nLocalPlayer >= m_lPieces.count() ||
        index.row() < 0 || index.row() >= m_lPieces[m_nLocalPlayer].count())
        return QVariant();

    const Letter aLetter(m_lPieces[m_nLocalPlayer][index.row()]);
    switch (role) {
      case WhatRole: return replaceLetter.value(aLetter.What, aLetter.What); break;
      case ValueRole: return aLetter.Value; break;
      case IsJokerRole: return aLetter.IsJoker; break;
      case IsRandomRole: return aLetter.IsRandom; break;
      case IsExchangeRole: return aLetter.IsExchange; break;
      case IsVisibleRole: return (aLetter.State == LetterState::lsRack); break;
    }

    return QVariant();
}

int rackmodel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_nRackSize;
}

void rackmodel::setInitialRack()
{
    m_pInitialRack.clear();
    if (m_nLocalPlayer < 0 || m_nLocalPlayer >= m_lPieces.count())
        return;

    for (int i = 0; i < m_lPieces[m_nLocalPlayer].count(); i++)
        m_pInitialRack.append(m_lPieces[m_nLocalPlayer][i]);
}

void rackmodel::setInitialRack(QList<Letter> aLetters)
{
    m_pInitialRack.clear();
    for (int i = 0; i < aLetters.count(); i++)
        m_pInitialRack.append(aLetters[i]);
}
