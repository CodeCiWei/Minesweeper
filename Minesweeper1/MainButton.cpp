#include "MainButton.h"
#include <QPainter>

MainButton::MainButton(QWidget* parent)
	:QPushButton(parent)
{
	resize(20, 20);
	pix_playing.load(":/icons/playing.png");
	pix_failed.load(":/icons/failed.png");
	pix_successed.load(":/icons/successed.png");
	setState(Playing);
}

void MainButton::setState(State state)
{
	m_state = state;
	update();
}

void MainButton::paintEvent(QPaintEvent* ev)
{
	Q_UNUSED(ev);
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing);
	const QPixmap* pix = nullptr;
	switch (m_state)
	{
		case Playing: pix = &pix_playing; break;
		case Failed: pix = &pix_failed; break;
		case Successed: pix = &pix_successed; break;
	}
	p.drawPixmap(rect(), *pix);
}
