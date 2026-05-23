#include <wx/filedlg.h>
#include <wx/filename.h>
#include <wx/ffile.h>
#include <wx/msgdlg.h>
#include <wx/textctrl.h>
#include <wx/wx.h>

class NotepadFrame final : public wxFrame {
public:
    NotepadFrame();

private:
    void CreateMenus();
    void UpdateTitle();
    bool ConfirmDiscardChanges();
    bool OpenDocument(const wxString& path);
    bool SaveDocument();
    bool SaveDocumentAs();
    bool SaveDocumentTo(const wxString& path);

    void OnNew(wxCommandEvent& event);
    void OnOpen(wxCommandEvent& event);
    void OnSave(wxCommandEvent& event);
    void OnSaveAs(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnTextChanged(wxCommandEvent& event);
    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);
    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnSelectAll(wxCommandEvent& event);
    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);
    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);

    wxTextCtrl* editor_ = nullptr;
    wxString currentPath_;
};

class NotepadApp final : public wxApp {
public:
    bool OnInit() override;
};

wxIMPLEMENT_APP(NotepadApp);

bool NotepadApp::OnInit()
{
    if (!wxApp::OnInit()) {
        return false;
    }

    auto* frame = new NotepadFrame();
    frame->Show(true);
    return true;
}

NotepadFrame::NotepadFrame()
    : wxFrame(nullptr, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(900, 700))
{
    CreateMenus();
    CreateStatusBar();
    SetMinSize(wxSize(400, 300));

    editor_ = new wxTextCtrl(
        this,
        wxID_ANY,
        wxEmptyString,
        wxDefaultPosition,
        wxDefaultSize,
        wxTE_MULTILINE | wxTE_PROCESS_TAB);

    auto* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(editor_, 1, wxEXPAND);
    SetSizer(sizer);

    Bind(wxEVT_TEXT, &NotepadFrame::OnTextChanged, this, editor_->GetId());
    Bind(wxEVT_CLOSE_WINDOW, &NotepadFrame::OnClose, this);

    UpdateTitle();
    SetStatusText("Ready");
    editor_->SetFocus();
}

void NotepadFrame::CreateMenus()
{
    auto* fileMenu = new wxMenu();
    fileMenu->Append(wxID_NEW, "&New\tCtrl+N", "Start a new document");
    fileMenu->Append(wxID_OPEN, "&Open...\tCtrl+O", "Open a text file");
    fileMenu->Append(wxID_SAVE, "&Save\tCtrl+S", "Save the current document");
    fileMenu->Append(wxID_SAVEAS, "Save &As...\tCtrl+Shift+S", "Save the current document to a new file");
    fileMenu->AppendSeparator();
    fileMenu->Append(wxID_EXIT, "E&xit\tCtrl+Q", "Exit NotepadCPP");

    auto* editMenu = new wxMenu();
    editMenu->Append(wxID_UNDO, "&Undo\tCtrl+Z", "Undo the last edit");
    editMenu->Append(wxID_REDO, "&Redo\tCtrl+Y", "Redo the last undone edit");
    editMenu->AppendSeparator();
    editMenu->Append(wxID_CUT, "Cu&t\tCtrl+X", "Cut the selected text");
    editMenu->Append(wxID_COPY, "&Copy\tCtrl+C", "Copy the selected text");
    editMenu->Append(wxID_PASTE, "&Paste\tCtrl+V", "Paste text from the clipboard");
    editMenu->AppendSeparator();
    editMenu->Append(wxID_SELECTALL, "Select &All\tCtrl+A", "Select all text");

    auto* menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, "&File");
    menuBar->Append(editMenu, "&Edit");
    SetMenuBar(menuBar);

    Bind(wxEVT_MENU, &NotepadFrame::OnNew, this, wxID_NEW);
    Bind(wxEVT_MENU, &NotepadFrame::OnOpen, this, wxID_OPEN);
    Bind(wxEVT_MENU, &NotepadFrame::OnSave, this, wxID_SAVE);
    Bind(wxEVT_MENU, &NotepadFrame::OnSaveAs, this, wxID_SAVEAS);
    Bind(wxEVT_MENU, &NotepadFrame::OnExit, this, wxID_EXIT);

    Bind(wxEVT_MENU, &NotepadFrame::OnUndo, this, wxID_UNDO);
    Bind(wxEVT_MENU, &NotepadFrame::OnRedo, this, wxID_REDO);
    Bind(wxEVT_MENU, &NotepadFrame::OnCut, this, wxID_CUT);
    Bind(wxEVT_MENU, &NotepadFrame::OnCopy, this, wxID_COPY);
    Bind(wxEVT_MENU, &NotepadFrame::OnPaste, this, wxID_PASTE);
    Bind(wxEVT_MENU, &NotepadFrame::OnSelectAll, this, wxID_SELECTALL);

    Bind(wxEVT_UPDATE_UI, &NotepadFrame::OnUpdateUndo, this, wxID_UNDO);
    Bind(wxEVT_UPDATE_UI, &NotepadFrame::OnUpdateRedo, this, wxID_REDO);
    Bind(wxEVT_UPDATE_UI, &NotepadFrame::OnUpdateCut, this, wxID_CUT);
    Bind(wxEVT_UPDATE_UI, &NotepadFrame::OnUpdateCopy, this, wxID_COPY);
    Bind(wxEVT_UPDATE_UI, &NotepadFrame::OnUpdatePaste, this, wxID_PASTE);
}

void NotepadFrame::UpdateTitle()
{
    const wxString documentName = currentPath_.empty()
        ? "Untitled"
        : wxFileName(currentPath_).GetFullName();
    const wxString modifiedMarker = editor_ != nullptr && editor_->IsModified() ? "*" : "";

    SetTitle(modifiedMarker + documentName + " - NotepadCPP");
}

bool NotepadFrame::ConfirmDiscardChanges()
{
    if (!editor_->IsModified()) {
        return true;
    }

    const wxString documentName = currentPath_.empty()
        ? "Untitled"
        : wxFileName(currentPath_).GetFullName();
    const int response = wxMessageBox(
        "Save changes to " + documentName + "?",
        "Unsaved Changes",
        wxYES_NO | wxCANCEL | wxICON_QUESTION,
        this);

    if (response == wxCANCEL) {
        return false;
    }

    if (response == wxYES) {
        return SaveDocument();
    }

    return true;
}

bool NotepadFrame::OpenDocument(const wxString& path)
{
    wxFFile file(path, "rb");
    wxString contents;

    if (!file.IsOpened() || !file.ReadAll(&contents)) {
        wxMessageBox("Cannot open file:\n" + path, "Open Error", wxOK | wxICON_ERROR, this);
        return false;
    }

    editor_->ChangeValue(contents);
    currentPath_ = path;
    editor_->DiscardEdits();
    UpdateTitle();
    SetStatusText("Opened " + path);
    return true;
}

bool NotepadFrame::SaveDocument()
{
    if (currentPath_.empty()) {
        return SaveDocumentAs();
    }

    return SaveDocumentTo(currentPath_);
}

bool NotepadFrame::SaveDocumentAs()
{
    wxString defaultDir;
    wxString defaultFile;

    if (!currentPath_.empty()) {
        const wxFileName fileName(currentPath_);
        defaultDir = fileName.GetPath();
        defaultFile = fileName.GetFullName();
    }

    wxFileDialog dialog(
        this,
        "Save text file",
        defaultDir,
        defaultFile,
        "Text files (*.txt)|*.txt|All files (*)|*",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_CANCEL) {
        return false;
    }

    return SaveDocumentTo(dialog.GetPath());
}

bool NotepadFrame::SaveDocumentTo(const wxString& path)
{
    wxFFile file(path, "wb");
    const bool saved = file.IsOpened()
        && file.Write(editor_->GetValue())
        && file.Close();

    if (!saved) {
        wxMessageBox("Cannot save file:\n" + path, "Save Error", wxOK | wxICON_ERROR, this);
        return false;
    }

    currentPath_ = path;
    editor_->DiscardEdits();
    UpdateTitle();
    SetStatusText("Saved " + path);
    return true;
}

void NotepadFrame::OnNew(wxCommandEvent&)
{
    if (!ConfirmDiscardChanges()) {
        return;
    }

    currentPath_.clear();
    editor_->ChangeValue(wxEmptyString);
    editor_->DiscardEdits();
    UpdateTitle();
    SetStatusText("New document");
}

void NotepadFrame::OnOpen(wxCommandEvent&)
{
    if (!ConfirmDiscardChanges()) {
        return;
    }

    wxFileDialog dialog(
        this,
        "Open text file",
        wxEmptyString,
        wxEmptyString,
        "Text files (*.txt)|*.txt|All files (*)|*",
        wxFD_OPEN | wxFD_FILE_MUST_EXIST);

    if (dialog.ShowModal() == wxID_CANCEL) {
        return;
    }

    OpenDocument(dialog.GetPath());
}

void NotepadFrame::OnSave(wxCommandEvent&)
{
    SaveDocument();
}

void NotepadFrame::OnSaveAs(wxCommandEvent&)
{
    SaveDocumentAs();
}

void NotepadFrame::OnExit(wxCommandEvent&)
{
    Close();
}

void NotepadFrame::OnClose(wxCloseEvent& event)
{
    if (ConfirmDiscardChanges()) {
        Destroy();
        return;
    }

    if (event.CanVeto()) {
        event.Veto();
    } else {
        event.Skip();
    }
}

void NotepadFrame::OnTextChanged(wxCommandEvent& event)
{
    UpdateTitle();
    event.Skip();
}

void NotepadFrame::OnUndo(wxCommandEvent&)
{
    if (editor_->CanUndo()) {
        editor_->Undo();
    }
}

void NotepadFrame::OnRedo(wxCommandEvent&)
{
    if (editor_->CanRedo()) {
        editor_->Redo();
    }
}

void NotepadFrame::OnCut(wxCommandEvent&)
{
    if (editor_->CanCut()) {
        editor_->Cut();
    }
}

void NotepadFrame::OnCopy(wxCommandEvent&)
{
    if (editor_->CanCopy()) {
        editor_->Copy();
    }
}

void NotepadFrame::OnPaste(wxCommandEvent&)
{
    if (editor_->CanPaste()) {
        editor_->Paste();
    }
}

void NotepadFrame::OnSelectAll(wxCommandEvent&)
{
    editor_->SelectAll();
}

void NotepadFrame::OnUpdateUndo(wxUpdateUIEvent& event)
{
    event.Enable(editor_ != nullptr && editor_->CanUndo());
}

void NotepadFrame::OnUpdateRedo(wxUpdateUIEvent& event)
{
    event.Enable(editor_ != nullptr && editor_->CanRedo());
}

void NotepadFrame::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable(editor_ != nullptr && editor_->CanCut());
}

void NotepadFrame::OnUpdateCopy(wxUpdateUIEvent& event)
{
    event.Enable(editor_ != nullptr && editor_->CanCopy());
}

void NotepadFrame::OnUpdatePaste(wxUpdateUIEvent& event)
{
    event.Enable(editor_ != nullptr && editor_->CanPaste());
}
