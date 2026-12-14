namespace SerwisKomputerowy_WPF
{
    public class Zlecenie
    {
        public string NumerZlecenia { get; set; }
        public string Klient { get; set; }
        public string ModelSprzetu { get; set; }
        public string OpisUsterki { get; set; }
        public string Priorytet { get; set; }
        public double KosztCalkowity { get; set; }

        public Zlecenie(string numer, string klient,
            string model, string usterka,
            string priorytet, double koszt)
        {
            NumerZlecenia = numer;
            Klient = klient;
            ModelSprzetu = model;
            OpisUsterki = usterka;
            Priorytet = priorytet;
            KosztCalkowity = koszt;
        }

        public override string ToString()
        {
            return NumerZlecenia + " | " +
                   Klient + " | " +
                   ModelSprzetu + " | " +
                   KosztCalkowity.ToString("F2") + " zl";
        }
    }
}