#include "pch.h"
#include "framework.h"

#ifndef SHARED_HANDLERS
#include "DictionaryApp.h"
#endif

#include "DictionaryAppDoc.h"
#include "DictionaryAppView.h"
#include "Logger.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CDictionaryAppView, CView)

BEGIN_MESSAGE_MAP(CDictionaryAppView, CView)

    ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
    ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
    ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CDictionaryAppView::OnFilePrintPreview)

    // Команды словаря
    ON_COMMAND(ID_DICT_LOADTEXT, &CDictionaryAppView::OnDictLoadtext)
    ON_COMMAND(ID_DICT_LOAD, &CDictionaryAppView::OnDictLoad)
    ON_COMMAND(ID_DICT_SAVE, &CDictionaryAppView::OnDictSave)
    ON_COMMAND(ID_DICT_SORTALPHA, &CDictionaryAppView::OnDictSortAlpha)
    ON_COMMAND(ID_DICT_SORTFREQ, &CDictionaryAppView::OnDictSortFreq)

    // Активность кнопок
    ON_UPDATE_COMMAND_UI(ID_DICT_LOADTEXT, &CDictionaryAppView::OnUpdateCommandAlwaysEnabled)
    ON_UPDATE_COMMAND_UI(ID_DICT_LOAD, &CDictionaryAppView::OnUpdateCommandAlwaysEnabled)
    ON_UPDATE_COMMAND_UI(ID_DICT_SAVE, &CDictionaryAppView::OnUpdateCommandAlwaysEnabled)
    ON_UPDATE_COMMAND_UI(ID_DICT_SORTALPHA, &CDictionaryAppView::OnUpdateCommandAlwaysEnabled)
    ON_UPDATE_COMMAND_UI(ID_DICT_SORTFREQ, &CDictionaryAppView::OnUpdateCommandAlwaysEnabled)

    ON_WM_CONTEXTMENU()
    ON_WM_RBUTTONUP()

END_MESSAGE_MAP()

CDictionaryAppView::CDictionaryAppView() noexcept
{
    // Начальный режим сортировки — по частоте
    currentSort = SortMode::ByFrequency;
}

CDictionaryAppView::~CDictionaryAppView()
{
}

BOOL CDictionaryAppView::PreCreateWindow(CREATESTRUCT& cs)
{
    return CView::PreCreateWindow(cs);
}

// Отрисовка словаря
void CDictionaryAppView::OnDraw(CDC* pDC)
{
    CDictionaryAppDoc* pDoc = GetDocument();
    if (!pDoc) return;

    std::vector<std::pair<std::string, int>> data;

    // Выбираем сортировку в зависимости от режима
    if (currentSort == SortMode::Alphabetical)
        data = pDoc->dictionary.GetAlphabetical();
    else
        data = pDoc->dictionary.GetByFrequency();

    int y = 20;
    for (auto& p : data)
    {
        CString word(p.first.c_str());
        CString line;
        line.Format(L"%s : %d", word, p.second);
        pDC->TextOutW(20, y, line);
        y += 20;
    }
}

// Загрузка текстового файла в словарь
void CDictionaryAppView::OnDictLoadtext()
{
    CFileDialog dlg(TRUE, _T("txt"), nullptr, 0, _T("Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
    if (dlg.DoModal() != IDOK)
        return;

    try
    {
        CString path = dlg.GetPathName();

        // Очищаем словарь перед загрузкой нового файла
        GetDocument()->dictionary.Clear();

        // Загружаем текст
        GetDocument()->dictionary.LoadTextFile(path);

        // Перерисовать View
        Invalidate();

        Logger::Instance().Log(LogLevel::Info, "Text file loaded");
    }
    catch (std::exception& e)
    {
        AfxMessageBox(CString(e.what()));
    }
}

// Загрузка словаря из файла
void CDictionaryAppView::OnDictLoad()
{
    CFileDialog dlg(TRUE, _T("dict"), nullptr, 0, _T("Dictionary Files (*.dict)|*.dict|All Files (*.*)|*.*||"));
    if (dlg.DoModal() != IDOK)
        return;

    try
    {
        CString path = dlg.GetPathName();
        GetDocument()->dictionary.LoadDictionary(std::string(CT2A(path)));
        Invalidate();
        Logger::Instance().Log(LogLevel::Info, "Dictionary loaded");
    }
    catch (std::exception& e)
    {
        AfxMessageBox(CString(e.what()));
    }
}

// Сохранение словаря в файл
void CDictionaryAppView::OnDictSave()
{
    CFileDialog dlg(FALSE, _T("dict"), nullptr, 0, _T("Dictionary Files (*.dict)|*.dict|All Files (*.*)|*.*||"));
    if (dlg.DoModal() != IDOK)
        return;

    try
    {
        CString path = dlg.GetPathName();
        GetDocument()->dictionary.SaveDictionary(std::string(CT2A(path)));
        Logger::Instance().Log(LogLevel::Info, "Dictionary saved");
    }
    catch (std::exception& e)
    {
        AfxMessageBox(CString(e.what()));
    }
}

// Установка сортировки по алфавиту
void CDictionaryAppView::OnDictSortAlpha()
{
    currentSort = SortMode::Alphabetical;
    Invalidate(); // перерисовать
}

// Установка сортировки по частоте
void CDictionaryAppView::OnDictSortFreq()
{
    currentSort = SortMode::ByFrequency;
    Invalidate(); // перерисовать
}

// Все кнопки словаря всегда активны
void CDictionaryAppView::OnUpdateCommandAlwaysEnabled(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(TRUE);
}

// Печать
void CDictionaryAppView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
    AFXPrintPreview(this);
#endif
}

BOOL CDictionaryAppView::OnPreparePrinting(CPrintInfo* pInfo)
{
    return DoPreparePrinting(pInfo);
}

void CDictionaryAppView::OnBeginPrinting(CDC*, CPrintInfo* /*pInfo*/) {}
void CDictionaryAppView::OnEndPrinting(CDC*, CPrintInfo* /*pInfo*/) {}

void CDictionaryAppView::OnRButtonUp(UINT, CPoint point)
{
    ClientToScreen(&point);
    OnContextMenu(this, point);
}

void CDictionaryAppView::OnContextMenu(CWnd*, CPoint point)
{
#ifndef SHARED_HANDLERS
    theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}

#ifdef _DEBUG
void CDictionaryAppView::AssertValid() const
{
    CView::AssertValid();
}

void CDictionaryAppView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CDictionaryAppDoc* CDictionaryAppView::GetDocument() const
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDictionaryAppDoc)));
    return (CDictionaryAppDoc*)m_pDocument;
}
#endif