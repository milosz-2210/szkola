
using System;
using System.Collections.ObjectModel;
using System.IO;
using System.Text;
using System.Windows;

namespace SerwisKomputerowy_WPF
{
    public partial class MainWindow : Window
    {
        ObservableCollection<Zlecenie> listaZlecen =
            new ObservableCollection<Zlecenie>();

        int licznikZlecen = 1;

        public MainWindow()
        {
            InitializeComponent();
            lstZlecenia.ItemsSource = listaZlecen;
        }

        private void sldPriorytet_ValueChanged(object sender,
            RoutedPropertyChangedEventArgs<double> e)
        {
            if (lblPriorytet == null)
                return;

            int priorytet = (int)sldPriorytet.Value;

            if (priorytet == 1)
                lblPriorytet.Text = "Standard (+0%)";
            else if (priorytet == 2)
                lblPriorytet.Text = "Pilny (+20%)";
            else if (priorytet == 3)
                lblPriorytet.Text = "Ekspres (+50%)";
        }

        private double ObliczKoszt()
        {
            double koszt = 0;

            if (chkChlodzenie.IsChecked == true)
                koszt = koszt + 80;

            if (chkSystem.IsChecked == true)
                koszt = koszt + 120;

            if (chkDane.IsChecked == true)
                koszt = koszt + 200;

            if (chkDiagnostyka.IsChecked == true)
                koszt = koszt + 50;

            int priorytet = (int)sldPriorytet.Value;

            if (priorytet == 2)
                koszt = koszt * 1.2;
            else if (priorytet == 3)
                koszt = koszt * 1.5;

            if (rbFirma.IsChecked == true)
                koszt = koszt * 0.9;

            return koszt;
        }

        private void btnOblicz_Click(object sender, RoutedEventArgs e)
        {
            double koszt = ObliczKoszt();

            lblKoszt.Text = koszt.ToString("F2") + " zl";
        }

        private void btnZatwierdz_Click(object sender, RoutedEventArgs e)
        {
            if (string.IsNullOrWhiteSpace(txtKlient.Text))
            {
                MessageBox.Show("Podaj nazwe klienta!");
                return;
            }

            if (string.IsNullOrWhiteSpace(txtModel.Text))
            {
                MessageBox.Show("Podaj model sprzetu!");
                return;
            }

            if (string.IsNullOrWhiteSpace(txtUsterka.Text))
            {
                MessageBox.Show("Podaj opis usterki!");
                return;
            }

            if (chkChlodzenie.IsChecked != true &&
                chkSystem.IsChecked != true &&
                chkDane.IsChecked != true &&
                chkDiagnostyka.IsChecked != true)
            {
                MessageBox.Show("Wybierz przynajmniej jedna usluge!");
                return;
            }

            double koszt = ObliczKoszt();

            int priorytet = (int)sldPriorytet.Value;
            string nazwaPriorytetu = "";

            if (priorytet == 1)
                nazwaPriorytetu = "Standard";
            else if (priorytet == 2)
                nazwaPriorytetu = "Pilny";
            else if (priorytet == 3)
                nazwaPriorytetu = "Ekspres";

            string numer = "ZLEC/2026/" +
                licznikZlecen.ToString("D3");

            Zlecenie noweZlecenie = new Zlecenie(
                numer,
                txtKlient.Text,
                txtModel.Text,
                txtUsterka.Text,
                nazwaPriorytetu,
                koszt
            );

            listaZlecen.Add(noweZlecenie);

            licznikZlecen++;

            MessageBox.Show("Dodano zlecenie!\nKoszt: " +
                koszt.ToString("F2") + " zl");

            txtKlient.Clear();
            txtModel.Clear();
            txtUsterka.Clear();

            rbPrywatny.IsChecked = true;

            chkChlodzenie.IsChecked = false;
            chkSystem.IsChecked = false;
            chkDane.IsChecked = false;
            chkDiagnostyka.IsChecked = false;

            sldPriorytet.Value = 1;
            lblKoszt.Text = "0,00 zl";
        }

        private void btnEksportuj_Click(object sender, RoutedEventArgs e)
        {
            using (StreamWriter plik = new StreamWriter(
                "raport_serwisowy.txt", false, Encoding.UTF8))
            {
                foreach (Zlecenie z in listaZlecen)
                {
                    plik.WriteLine(
                        z.NumerZlecenia + ";" +
                        z.Klient + ";" +
                        z.ModelSprzetu + ";" +
                        z.OpisUsterki + ";" +
                        z.Priorytet + ";" +
                        z.KosztCalkowity.ToString("F2")
                    );
                }
            }

            MessageBox.Show("Raport zostal zapisany!");
        }
    }
}
