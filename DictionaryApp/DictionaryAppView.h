
// DictionaryAppView.h: интерфейс класса CDictionaryAppView
//

#pragma once


class CDictionaryAppView : public CView
{
protected: // создать только из сериализации
	CDictionaryAppView() noexcept;
	DECLARE_DYNCREATE(CDictionaryAppView)


// Атрибуты
public:
	CDictionaryAppDoc* GetDocument() const;

// Операции
public:

// Переопределение
public:
	virtual void OnDraw(CDC* pDC);  // переопределено для отрисовки этого представления
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Реализация
public:
	virtual ~CDictionaryAppView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Созданные функции схемы сообщений
protected:
	// режим сортировки
	enum class SortMode { ByFrequency, Alphabetical };
	SortMode currentSort = SortMode::ByFrequency;

	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnDictLoadtext();
	afx_msg void OnDictLoad();
	afx_msg void OnDictSave();
	afx_msg void OnDictSortAlpha();
	afx_msg void OnDictSortFreq();

	afx_msg void OnUpdateCommandAlwaysEnabled(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // версия отладки в DictionaryAppView.cpp
inline CDictionaryAppDoc* CDictionaryAppView::GetDocument() const
   { return reinterpret_cast<CDictionaryAppDoc*>(m_pDocument); }
#endif

