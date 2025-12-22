#include "editstate.h"

EditState::EditState(QObject *parent)
    : QObject(parent)
    , currentState(CLEAN)
{
}

void EditState::markDirty()
{
    if (currentState != DIRTY) {
        currentState = DIRTY;
        emit stateChanged(DIRTY);
    }
}

void EditState::markClean()
{
    if (currentState != CLEAN) {
        currentState = CLEAN;
        emit stateChanged(CLEAN);
    }
}

void EditState::markSaving()
{
    if (currentState != SAVING) {
        currentState = SAVING;
        emit stateChanged(SAVING);
    }
}

EditState::State EditState::getState() const
{
    return currentState;
}

void EditState::pushChange(const QString& fieldName,
                           const QVariant& oldValue,
                           const QVariant& newValue)
{
    // Only push if values are actually different
    if (oldValue == newValue) {
        return;
    }

    undoStack.push(qMakePair(fieldName, qMakePair(oldValue, newValue)));

    // Clear redo stack when new change is made
    redoStack.clear();

    markDirty();
    emitStackAvailability();
}

bool EditState::canUndo() const
{
    return !undoStack.isEmpty();
}

bool EditState::canRedo() const
{
    return !redoStack.isEmpty();
}

QString EditState::undo()
{
    if (!canUndo()) {
        return QString();
    }

    auto change = undoStack.pop();
    redoStack.push(change);

    emitStackAvailability();

    return change.first;  // Return field name
}

QString EditState::redo()
{
    if (!canRedo()) {
        return QString();
    }

    auto change = redoStack.pop();
    undoStack.push(change);

    markDirty();
    emitStackAvailability();

    return change.first;  // Return field name
}

void EditState::clearHistory()
{
    undoStack.clear();
    redoStack.clear();
    markClean();
    emitStackAvailability();
}

QString EditState::getLastChangeField() const
{
    if (undoStack.isEmpty()) {
        return QString();
    }
    return undoStack.top().first;
}

void EditState::emitStackAvailability()
{
    emit undoAvailable(canUndo());
    emit redoAvailable(canRedo());
}
