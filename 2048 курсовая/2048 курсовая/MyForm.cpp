#include "MyForm.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <stdlib.h>

using namespace System;
using namespace System::Windows::Forms;
using namespace My2048курсовая;
[STAThread]
int main(array<System::String^>^ arg)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew MyForm);
	return 0;
}

inline System::Void My2048курсовая::MyForm::MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
	diva = gcnew array<Button^, 2>(4, 4);
	timer1->Start();
	this->KeyPreview = true;
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++) {
			Button^ btn = gcnew Button();
			btn->Font = gcnew System::Drawing::Font("Arial", 22);;
			btn->FlatStyle = FlatStyle::Flat;
			btn->FlatAppearance->BorderSize = 1;
			btn->Size = Drawing::Size(sizecell, sizecell);
			btn->Location = Drawing::Point(30 + i * sizecell, 30 + j * sizecell);
			btn->BackColor = Color::DarkGray;
			Controls->Add(btn);
			diva[j, i] = btn;
		}
	}
	NewCell();
}

System::Void My2048курсовая::MyForm::timer1_Tick(System::Object^ sender, System::EventArgs^ e)
{
	
	if (up)
	{
		label1->Text = "Вверх";
		up = 0;
		Dvizenievverh();
	}
	if (left)
	{
		label1->Text = "Влево";
		left = 0;
		Dvizenievlevo();
	}
	if (down)
	{
		label1->Text = "Вниз";
		down = 0;
		Dvizenievniz();
	}

	if (right)
	{
		label1->Text = "Вправо";
		right = 0;
		Dvizenievpravo();
	}
	label3->Text = Convert::ToString(score);
}
System::Void My2048курсовая::MyForm::Dvizenievniz() {
	for (int i = 0; i < 4; i++) {
		// Сначала сдвигаем все плитки вниз
		for (int j = 3; j >= 0; j--) {
			if (diva[j, i]->Text == "") {
				for (int k = j - 1; k >= 0; k--) {
					if (diva[k, i]->Text != "") {
						CellColor(j, i, Convert::ToInt32(diva[k, i]->Text));
						CellColor(k, i, 0);
						vniz = true;
						break;
					}
				}
			}
		}

		// Теперь объединяем плитки снизу вверх
		for (int j = 3; j > 0; j--) {
			if (diva[j, i]->Text != "" && diva[j, i]->Text == diva[j - 1, i]->Text) {
				int value = Int32::Parse(diva[j, i]->Text) * 2;
				CellColor(j, i, value);
				CellColor(j - 1, i, 0);
				vniz = true;
				score += value;

				// Сдвигаем все плитки после объединения
				for (int k = j - 1; k > 0; k--) {
					if (diva[k - 1, i]->Text != "") {
						CellColor(k, i, Convert::ToInt32(diva[k - 1, i]->Text));
						CellColor(k - 1, i, 0);
					}
				}
			}
		}
	}

	if (vniz) {
		NewCell();
		proverka();
	}
	vniz = 0;
	return System::Void();
}

System::Void My2048курсовая::MyForm::Dvizenievpravo() {
	for (int i = 0; i < 4; i++) {
		// Сначала сдвигаем все плитки вправо
		for (int j = 3; j >= 0; j--) {
			if (diva[i, j]->Text == "") {
				for (int k = j - 1; k >= 0; k--) {
					if (diva[i, k]->Text != "") {
						CellColor(i, j, Convert::ToInt32(diva[i, k]->Text));
						CellColor(i, k, 0);
						vpravo = true;
						break;
					}
				}
			}
		}

		// Теперь объединяем плитки справа налево
		for (int j = 3; j > 0; j--) {
			if (diva[i, j]->Text != "" && diva[i, j]->Text == diva[i, j - 1]->Text) {
				int value = Int32::Parse(diva[i, j]->Text) * 2;
				CellColor(i, j, value);
				CellColor(i, j - 1, 0);
				vpravo = true;
				score += value;

				// Сдвигаем все плитки после объединения
				for (int k = j - 1; k > 0; k--) {
					if (diva[i, k - 1]->Text != "") {
						CellColor(i, k, Convert::ToInt32(diva[i, k - 1]->Text));
						CellColor(i, k - 1, 0);
					}
				}
			}
		}
	}

	if (vpravo) {
		NewCell();
		proverka();
	}
	vpravo = 0;
	return System::Void();
}
System::Void My2048курсовая::MyForm::Dvizenievlevo() {
	for (int i = 0; i < 4; i++) {
		// Сначала сдвигаем все плитки влево
		for (int j = 0; j < 4; j++) {
			if (diva[i, j]->Text == "") {
				for (int k = j + 1; k < 4; k++) {
					if (diva[i, k]->Text != "") {
						CellColor(i, j, Convert::ToInt32(diva[i, k]->Text));
						CellColor(i, k, 0);
						vlevo = true;
						break;
					}
				}
			}
		}

		// Теперь объединяем плитки слева направо
		for (int j = 0; j < 3; j++) {
			if (diva[i, j]->Text != "" && diva[i, j]->Text == diva[i, j + 1]->Text) {
				int value = Int32::Parse(diva[i, j]->Text) * 2;
				CellColor(i, j, value);
				CellColor(i, j + 1, 0);
				vlevo = true;
				score += value;

				// Сдвигаем все плитки после объединения
				for (int k = j + 1; k < 3; k++) {
					if (diva[i, k + 1]->Text != "") {
						CellColor(i, k, Convert::ToInt32(diva[i, k + 1]->Text));
						CellColor(i, k + 1, 0);
					}
				}
			}
		}
	}

	if (vlevo) {
		NewCell();
		proverka();
	}
	vlevo = 0;
	return System::Void();
}
System::Void My2048курсовая::MyForm::button1_Click(System::Object^ sender, System::EventArgs^ e)
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			CellColor(i, j, 0);
		}
	}
	score = 0;
	NewCell();
	label1->Text = "Начата новая игра";
	return System::Void();
}
System::Void My2048курсовая::MyForm::button2_Click(System::Object^ sender, System::EventArgs^ e)
{
	MessageBox::Show("Задача игры состоит в том, чтобы в игровом поле 4х4 соединить плитки с одинаковыми числами при помощи клавиш движения(WASD, где W - кнопка сдвига плиток вверх, A - кнопка влево,S - кнопка вниз,D - кнопка вправо), чтобы получить плитку с числом 2048. Все плитки двигаются в ту сторону, в какую направлена соответстующая клавиша. Кнопка (Начать заново) обнуляет поле и ваш счёт. В каждом раунде появляется плитка номинала «2» (с вероятностью 80 %) или «4» (с вероятностью 20 %)", "Об игре 2048.", MessageBoxButtons::OK, MessageBoxIcon::Question);
	return System::Void();
}
System::Void My2048курсовая::MyForm::proverka()
{
	int emptyCellsCount = 0;
	array<bool, 2>^ isEmpty = gcnew array<bool, 2>(4, 4);
	
	for (int i = 0; i < 4; i++)// Подсчет количества пустых клеток и заполнение массива isEmpty
	{
		for (int j = 0; j < 4; j++)
		{
			isEmpty[i, j] = (diva[i, j]->Text == "");
			if (isEmpty[i, j]) emptyCellsCount++;
		}
	}

	
	if (emptyCellsCount == 0) { // Если нет пустых клеток и невозможен ход, выводим сообщение о проигрыше
		bool canMove = false;
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				if (diva[i, j]->Text != "" && diva[i, j]->Text == diva[i, j + 1]->Text)
				{
					canMove = true;
					break;
				}
			}
		}

		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				if (diva[j, i]->Text != "" && diva[j, i]->Text == diva[j + 1, i]->Text)
				{
					canMove = true;
					break;
				}
			}
		}

		if (!canMove) {
			MessageBox::Show("Вы проиграли!", "Проигрыш", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return System::Void();
		}
	}

	return System::Void();
}
System::Void My2048курсовая::MyForm::Dvizenievverh() {
	for (int i = 0; i < 4; i++) {
		// Сначала сдвигаем все плитки вверх
		for (int j = 0; j < 4; j++) {
			if (diva[j, i]->Text == "") {
				for (int k = j + 1; k < 4; k++) {
					if (diva[k, i]->Text != "") {
						CellColor(j, i, Convert::ToInt32(diva[k, i]->Text));
						CellColor(k, i, 0);
						vverh = true;
						break;
					}
				}
			}
		}

		// Теперь объединяем плитки сверху вниз
		for (int j = 0; j < 3; j++) {
			if (diva[j, i]->Text != "" && diva[j, i]->Text == diva[j + 1, i]->Text) {
				int value = Int32::Parse(diva[j, i]->Text) * 2;
				CellColor(j, i, value);
				CellColor(j + 1, i, 0);
				vverh = true;
				score += value;

				// Сдвигаем все плитки после объединения
				for (int k = j + 1; k < 3; k++) {
					if (diva[k + 1, i]->Text != "") {
						CellColor(k, i, Convert::ToInt32(diva[k + 1, i]->Text));
						CellColor(k + 1, i, 0);
					}
				}
			}
		}
	}

	if (vverh) {
		NewCell();
		proverka();
	}
	vverh = 0;
	return System::Void();
}

System::Void My2048курсовая::MyForm::CellColor(int x, int y, int t)
{
	switch (t)
	{
	case 0:
		diva[x, y]->BackColor = Color::DarkGray;
		diva[x, y]->Text = "";
		break;
	case 2:
		diva[x, y]->BackColor = Color::Coral;
		diva[x, y]->Text = "2";
		break;
	case 4:
		diva[x, y]->BackColor = Color::LightCoral;
		diva[x, y]->Text = "4";
		break;
	case 8:
		diva[x, y]->BackColor = Color::DarkSalmon;
		diva[x, y]->Text = "8";
		break;
	case 16:
		diva[x, y]->BackColor = Color::HotPink;
		diva[x, y]->Text = "16";
		break;
	case 32:
		diva[x, y]->BackColor = Color::MediumOrchid;
		diva[x, y]->Text = "32";
		break;
	case 64:
		diva[x, y]->BackColor = Color::BlueViolet;
		diva[x, y]->Text = "64";
		break;
	case 128:
		diva[x, y]->BackColor = Color::Violet;
		diva[x, y]->Text = "128";
		break;
	case 256:
		diva[x, y]->BackColor = Color::MediumVioletRed;
		diva[x, y]->Text = "256";
		break;
	case 512:
		diva[x, y]->BackColor = Color::LightPink;
		diva[x, y]->Text = "512";
		break;
	case 1024:
		diva[x, y]->BackColor = Color::PaleVioletRed;
		diva[x, y]->Text = "1024";
		break;
	case 2048:
		diva[x, y]->BackColor = Color::DarkMagenta;
		diva[x, y]->Text = "2048";
		MessageBox::Show("Вы достигли числа 2048 и выиграли! Нажмите ОК для просмотра поля.", "Поздравляю!", MessageBoxButtons::OK, MessageBoxIcon::Information);
		break;
		break;
	default:
		break;
	}
	
	return System::Void();
}

System::Void My2048курсовая::MyForm::NewCell()
{
	Random^ rnd = gcnew Random();
	int emptyCellsCount = 0;
	array<bool, 2>^ isEmpty = gcnew array<bool, 2>(4, 4);
	// Подсчет количества пустых клеток и заполнение массива isEmpty
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			isEmpty[i, j] = (diva[i, j]->Text == "");
			if (isEmpty[i, j]) emptyCellsCount++;
		}
	}
	int x = rnd->Next(4);
	int y = rnd->Next(4);

	// Пока выбранная клетка не пустая, ищем новую клетку
	while (!isEmpty[y, x])
	{
		x = rnd->Next(4);
		y = rnd->Next(4);
	}

	// Генерация либо 2, либо 4 в новой клетке
	int value = (rnd->Next(10) < 8) ? 2 : 4;
	CellColor(y, x, value);
	score += value;

	return System::Void();
}

System::Void My2048курсовая::MyForm::MyForm_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
{
	label5 -> Text = " ";
	if (e->KeyCode == Keys::W || e->KeyCode == Keys::Up) {
		Console::WriteLine("W pressed");
		for (int i = 0; i < 4; i++)
		{
			for (int j = 1; j < 4; j++)
			{
				if (diva[j, i]->Text != "")
				{
					for (int k = j - 1; k >= 0; k--)
					{
						if (diva[k, i]->Text == "")
						{
							up = 1;
						}
						else if (diva[k, i]->Text == diva[k + 1, i]->Text)
						{
							up = 1;
							break;
						}
						else
						{
							break;
						}
					}
				}
			}
		}
	}
	else if (e->KeyCode == Keys::A || e->KeyCode == Keys::Left) {
		Console::WriteLine("A pressed");
		for (int i = 0; i < 4; i++)
		{
			for (int j = 1; j < 4; j++)
			{
				if (diva[i, j]->Text != "")
				{
					for (int k = j - 1; k >= 0; k--)
					{
						if (diva[i, k]->Text == "")
						{
							left = 1;
						}
						else if (diva[i, k]->Text == diva[i, k + 1]->Text)
						{
							left = 1;
							break;
						}
						else
						{
							break;
						}
					}
				}
			}
		}
	}
	else if (e->KeyCode == Keys::S || e->KeyCode == Keys::Down) {
		Console::WriteLine("S pressed");
		for (int j = 0; j < 4; j++)
		{
			for (int i = 2; i >= 0; i--)
			{
				if (diva[i, j]->Text != "")
				{
					for (int k = i + 1; k < 4; k++)
					{
						if (diva[k, j]->Text == "")
						{
							down = 1;
						}
						else if (diva[k, j]->Text == diva[k - 1, j]->Text)
						{
							down = 1;
							break;
						}
						else
						{
							break;
						}
					}
				}
			}
		}
	}
	else if (e->KeyCode == Keys::D || e->KeyCode == Keys::Right) {
		Console::WriteLine("D pressed");
		for (int i = 0; i < 4; i++)
		{
			for (int j = 2; j >= 0; j--)
			{
				if (diva[i, j]->Text != "")
				{
					for (int k = j + 1; k < 4; k++)
					{
						if (diva[i, k]->Text == "")
						{
							right = 1;
						}
						else if (diva[i, k]->Text == diva[i, k - 1]->Text)
						{
							right = 1;
							break;
						}
						else
						{
							break;
						}
					}
				}
			}
		}
	}


	return System::Void();
}

