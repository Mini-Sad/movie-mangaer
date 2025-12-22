#ifndef EDITSTATE_H
#define EDITSTATE_H

#include <QObject>
#include <QStack>
#include <QPair>
#include <QString>
#include <QVariant>

/**
 * @brief Tracks edit state for media objects (dirty/clean)
 * and provides undo/redo functionality
 */
class EditState : public QObject
{
    Q_OBJECT

public:
    enum State {
        CLEAN,      // No unsaved changes
        DIRTY,      // Has unsaved changes
        SAVING      // Currently being saved
    };

    explicit EditState(QObject *parent = nullptr);

    // State management
    void markDirty();
    void markClean();
    void markSaving();
    State getState() const;

    // Undo/Redo functionality
    void pushChange(const QString& fieldName,
                    const QVariant& oldValue,
                    const QVariant& newValue);
    bool canUndo() const;
    bool canRedo() const;

    // Returns field name of the change that was undone
    QString undo();

    // Returns field name of the change that was redone
    QString redo();

    void clearHistory();

    // Get last change info (for debugging/status messages)
    QString getLastChangeField() const;

signals:
    void stateChanged(State newState);
    void undoAvailable(bool available);
    void redoAvailable(bool available);

private:
    State currentState;

    // Stack format: QPair<fieldName, QPair<oldValue, newValue>>
    QStack<QPair<QString, QPair<QVariant, QVariant>>> undoStack;
    QStack<QPair<QString, QPair<QVariant, QVariant>>> redoStack;

    void emitStackAvailability();
};

#endif // EDITSTATE_H
