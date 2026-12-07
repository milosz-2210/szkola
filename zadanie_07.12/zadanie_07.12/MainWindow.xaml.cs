
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows;

namespace zadanie_07._12
{
    public partial class MainWindow : Window
    {
        List<Uczen> uczniowie = new List<Uczen>();

        public MainWindow()
        {
            InitializeComponent();

            Wczytaj();
            Odswiez();
        }

        void Wczytaj()
        {
            string sciezka = Path.Combine(
                AppDomain.CurrentDomain.BaseDirectory,
                "a.txt"
            );

            if (File.Exists(sciezka))
            {
                string[] dane = File.ReadAllLines(sciezka);

                foreach (string linia in dane)
                {
                    string[] elementy = linia.Split(' ');

                    if (elementy.Length == 4)
                    {
                        Uczen u = new Uczen();

                        u.Imie = elementy[0];
                        u.Nazwisko = elementy[1];
                        u.Klasa = elementy[2];
                        u.Nr = int.Parse(elementy[3]);

                        uczniowie.Add(u);
                    }
                }
            }
            else
            {
                MessageBox.Show("Nie znaleziono pliku a.txt");
            }
        }

        void Sortuj_Click(object sender, RoutedEventArgs e)
        {
            uczniowie = uczniowie
                .OrderBy(u => u.Klasa)
                .ThenBy(u => u.Nazwisko)
                .ToList();

            Odswiez();

            string sciezka = Path.Combine(
                AppDomain.CurrentDomain.BaseDirectory,
                "b.txt"
            );

            List<string> dane = new List<string>();

            foreach (Uczen u in uczniowie)
            {
                dane.Add(u.Imie + " " + u.Nazwisko + " " +
                         u.Klasa + " " + u.Nr);
            }

            File.WriteAllLines(sciezka, dane);

            MessageBox.Show("Posortowano i zapisano do b.txt");
        }

        void Odswiez()
        {
            Tabela2blo.ItemsSource = uczniowie.Where(u => u.Klasa == "2blo").ToList();

            Tabela2me.ItemsSource = uczniowie.Where(u => u.Klasa == "2me").ToList();

            Tabela3alo.ItemsSource = uczniowie.Where(u => u.Klasa == "3alo").ToList();

            Tabela4blo.ItemsSource = uczniowie.Where(u => u.Klasa == "4blo").ToList();

            Tabela4tp.ItemsSource = uczniowie.Where(u => u.Klasa == "4tp").ToList();
        }
    }

    class Uczen
    {
        public string Imie { get; set; }
        public string Nazwisko { get; set; }
        public string Klasa { get; set; }
        public int Nr { get; set; }
    }
}
