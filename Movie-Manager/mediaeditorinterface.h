#ifndef MEDIAEDITORINTERFACE_H
#define MEDIAEDITORINTERFACE_H

/**
 * @brief Abstract interface for all inline media editors
 *
 * Ensures consistent behavior across Movie, Serie, Season, and Episode editors.
 * MainWindow can interact with all editors through this common interface.
 */
class IMediaEditor
{
public:
    virtual ~IMediaEditor() = default;

    /**
     * @brief Load media data from model into UI widgets
     */
    virtual void loadMedia() = 0;

    /**
     * @brief Save edited data from UI widgets back to model
     * Should call saveToJson() in MainWindow after committing
     */
    virtual void saveMedia() = 0;

    /**
     * @brief Discard unsaved changes and reload from model
     */
    virtual void cancelEdit() = 0;

    /**
     * @brief Check if editor has unsaved changes
     * @return true if dirty (unsaved changes exist)
     */
    virtual bool isDirty() const = 0;

    /**
     * @brief Validate current data in UI widgets
     * @return true if all fields are valid, false otherwise
     */
    virtual bool validate() = 0;

    /**
     * @brief Toggle edit mode (read-only vs editable)
     * @param readOnly true for read-only mode, false for edit mode
     */
    virtual void setReadOnly(bool readOnly) = 0;

    /**
     * @brief Focus the primary field (usually name/title)
     * Used when creating new items for immediate editing
     */
    virtual void focusPrimaryField() = 0;
};

#endif // MEDIAEDITORINTERFACE_H
