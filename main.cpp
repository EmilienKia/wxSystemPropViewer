#include <wx/wx.h>
#include <wx/dataview.h>
#include <wx/clipbrd.h>
#include <wx/colour.h>
#include <wx/notebook.h>
#include <map>

class ColorRenderer : public wxDataViewCustomRenderer {
public:
    ColorRenderer() : wxDataViewCustomRenderer("string", wxDATAVIEW_CELL_INERT, 0) {}

    bool Render(wxRect cell, wxDC* dc, int state) override {
        wxBrush brush(m_color);
        dc->SetBrush(brush);
        dc->SetPen(*wxTRANSPARENT_PEN);
        wxRect box = cell;
        box.Deflate(4);
        dc->DrawRectangle(box);
        return true;
    }

    bool SetValue(const wxVariant& value) override {
        m_color = wxColour(value.GetString());
        return true;
    }

    bool GetValue(wxVariant& value) const override {
        value = m_color.GetAsString();
        return true;
    }

    wxSize GetSize() const override {
        return wxSize(96, 24); // Fixed size for color box
    }

private:
    wxColour m_color;
};

class SystemColorsPage : public wxPanel {
public:
    SystemColorsPage(wxWindow* parent) : wxPanel(parent) {
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        m_dataView = new wxDataViewListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxDV_ROW_LINES);

        m_dataView->AppendTextColumn("Color Name", wxDATAVIEW_CELL_INERT, 200, wxALIGN_LEFT);
        m_dataView->AppendTextColumn("Hex Value", wxDATAVIEW_CELL_INERT, 100, wxALIGN_LEFT);

        auto* renderer = new ColorRenderer();
        m_dataView->AppendColumn(new wxDataViewColumn("Preview", renderer, 2, 80, wxALIGN_CENTER));

        std::map<wxSystemColour, wxString> colorNames = {
                { wxSYS_COLOUR_SCROLLBAR,      "SCROLLBAR" },
                { wxSYS_COLOUR_DESKTOP,        "DESKTOP" },
                { wxSYS_COLOUR_ACTIVECAPTION,  "ACTIVECAPTION" },
                { wxSYS_COLOUR_INACTIVECAPTION,"INACTIVECAPTION" },
                { wxSYS_COLOUR_MENU,           "MENU" },
                { wxSYS_COLOUR_WINDOW,         "WINDOW" },
                { wxSYS_COLOUR_WINDOWFRAME,    "WINDOWFRAME" },
                { wxSYS_COLOUR_MENUTEXT,       "MENUTEXT" },
                { wxSYS_COLOUR_WINDOWTEXT,     "WINDOWTEXT" },
                { wxSYS_COLOUR_CAPTIONTEXT,    "CAPTIONTEXT" },
                { wxSYS_COLOUR_ACTIVEBORDER,   "ACTIVEBORDER" },
                { wxSYS_COLOUR_INACTIVEBORDER, "INACTIVEBORDER" },
                { wxSYS_COLOUR_APPWORKSPACE,   "APPWORKSPACE" },
                { wxSYS_COLOUR_HIGHLIGHT,      "HIGHLIGHT" },
                { wxSYS_COLOUR_HIGHLIGHTTEXT,  "HIGHLIGHTTEXT" },
                { wxSYS_COLOUR_BTNFACE,        "BTNFACE" },
                { wxSYS_COLOUR_BTNSHADOW,      "BTNSHADOW" },
                { wxSYS_COLOUR_GRAYTEXT,       "GRAYTEXT" },
                { wxSYS_COLOUR_BTNTEXT,        "BTNTEXT" },
                { wxSYS_COLOUR_INACTIVECAPTIONTEXT, "INACTIVECAPTIONTEXT" },
                { wxSYS_COLOUR_BTNHIGHLIGHT,   "BTNHIGHLIGHT" },
                { wxSYS_COLOUR_3DDKSHADOW,     "3DDKSHADOW" },
                { wxSYS_COLOUR_3DLIGHT,        "3DLIGHT" },
                { wxSYS_COLOUR_INFOTEXT,       "INFOTEXT" },
                { wxSYS_COLOUR_INFOBK,         "INFOBK" },
                { wxSYS_COLOUR_LISTBOX,        "LISTBOX" },
                { wxSYS_COLOUR_HOTLIGHT,       "HOTLIGHT" },
                { wxSYS_COLOUR_GRADIENTACTIVECAPTION, "GRADIENTACTIVECAPTION" },
                { wxSYS_COLOUR_GRADIENTINACTIVECAPTION, "GRADIENTINACTIVECAPTION" },
                { wxSYS_COLOUR_MENUHILIGHT,    "MENUHILIGHT" },
                { wxSYS_COLOUR_MENUBAR,        "MENUBAR" },
        };

        for (const auto& [sysColor, name] : colorNames) {
            wxColour color = wxSystemSettings::GetColour(sysColor);
            wxString hex = wxString::Format("#%02X%02X%02X", color.Red(), color.Green(), color.Blue());
            wxVector<wxVariant> row;
            row.push_back(wxVariant(name));
            row.push_back(wxVariant(hex));
            row.push_back(wxVariant(color.GetAsString()));
            m_dataView->AppendItem(row);
            m_colorMap[name] = wxString::Format("wxSYS_COLOUR_%s", name);
        }

        m_dataView->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &SystemColorsPage::OnItemActivated, this);

        sizer->Add(m_dataView, 1, wxEXPAND | wxALL, 5);
        SetSizer(sizer);
    }

private:
    wxDataViewListCtrl* m_dataView;
    std::map<wxString, wxString> m_colorMap;

    void CopyToClipboard(const wxString& text) {
        if (wxTheClipboard->Open()) {
            wxTheClipboard->SetData(new wxTextDataObject(text));
            wxTheClipboard->Close();
        }
    }

    void OnItemActivated(wxDataViewEvent& event) {
        int row = m_dataView->ItemToRow(event.GetItem());
        int col = event.GetColumn();

        if (row >= 0) {
            wxVariant value;
            m_dataView->GetValue(value, row, col);

            if (col == 0) { // Color name
                wxString name = value.GetString();
                CopyToClipboard(m_colorMap[name]);
            } else if (col == 1 || col == 2) { // Hex or color box
                wxVariant hex;
                m_dataView->GetValue(hex, row, 1);
                CopyToClipboard(hex.GetString());
            }
        }
    }
};


class MyFrame : public wxFrame {
public:
    MyFrame()
            : wxFrame(nullptr, wxID_ANY, "wxSystemColours Viewer", wxDefaultPosition, wxSize(700, 600))
    {
        wxNotebook* notebook = new wxNotebook(this, wxID_ANY);
        notebook->AddPage(new SystemColorsPage(notebook), "System Colors");
    }
};

class MyApp : public wxApp {
public:
    bool OnInit() override {
        MyFrame* frame = new MyFrame();
        frame->Show();
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);