// Datastructures.cc

#include "datastructures.hh"

#include <random>
#include <algorithm>
#include <unordered_set>
#include <set>
#include <queue>
#include <functional>
#include <map>

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

Datastructures::Datastructures()
{

}

Datastructures::~Datastructures()
{

}

bool Datastructures::add_beacon(BeaconID id, Name const& name, Coord xy, Color color)
{
    // Tarkastetaan onko kyseinen majakka jo lisätty tietorakenteeseen
    if (beacons_.find(id) != beacons_.end()) {
        return false;
    }

    // Lasketaan majakan kirkkaus määrritellyn funktion mukaan.
    int brightness = color.r * 3 + color.g * 6 + color.b;

    // Sijoitetaan alkio tietorakenteeseen. Majakalla ei ole aluksi valonsädettä, joten
    // asetetaan sen arvoksi "tyhjä" (nullopt).
    beacons_.emplace(id, Beacon{name, xy, color, brightness, std::nullopt, {} });

    return true;
}

int Datastructures::beacon_count()
{
    // Laskee majakoiden määrän ja muuntaa unsigned long -tyyppisen muuttujan int-tyyppiseksi.
    return static_cast<int>(beacons_.size());
}

void Datastructures::clear_beacons()
{
    // Komento poista majakat, jolloin myös niiden valonsäteet poistuvat.
    beacons_.clear();
}

std::vector<BeaconID> Datastructures::all_beacons()
{
    std::vector<BeaconID> beacons;

    // Varataan vektorille tarpeeksi muistia ennen sen täyttämistä, jolloin vältytään
    // uudelleenallokoinnilta, mikä johtaisi alkioiden jatkuvaan kopiointiin
    // uuteen suurempaan vektoriin ja hidastaisi ohjelman toimintaa turhaan.
    beacons.reserve(beacons_.size());

    for (const auto& pair : beacons_) {
        beacons.push_back(pair.first);
    }

    return beacons;
}

Name Datastructures::get_name(BeaconID id)
{
    // Tallennetaan tieto id:n löytymisestä iteraattoriin
    auto it = beacons_.find(id);

    // Jos iteraattorin arvo ei ole end(), palautetaan majakan nimi.
    if (it != beacons_.end()) {
        return it->second.name;
    }
    return NO_NAME;
}

Coord Datastructures::get_coordinates(BeaconID id)
{
    // Tallennetaan tieto id:n löytymisestä iteraattoriin
    auto it = beacons_.find(id);

    // Jos iteraattorin arvo ei ole end(), palautetaan majakan koordinaatit.
    if (it != beacons_.end()) {
        return it->second.coordinates;
    }
    return NO_COORD;
}

Color Datastructures::get_color(BeaconID id)
{
    // Tallennetaan tieto id:n löytymisestä iteraattoriin
    auto it = beacons_.find(id);

    // Jos iteraattorin arvo ei ole end(), palautetaan majakan valon väri.
    if (it != beacons_.end()) {
        return it->second.color;
    }
    return NO_COLOR;
}

std::vector<BeaconID> Datastructures::beacons_alphabetically()
{
    // Koska usealla majakalla voi olla sama nimi, on hyödynnettävä multimap-tietorakennetta
    // normaalin map:n sijaan.
    std::multimap<Name, BeaconID> beacons;

    // Lisätään alkiot map-tietorakenteeseen, joka automaattisesti järjestää ne aakkosjärjestyksen.
    for (const auto& [id, beacon] : beacons_) {
        beacons.emplace(beacon.name, id);
    }

    // Lisätään alkiot vektoriin funktion palauttamista varten.
    // Varataan vektorille valmiiksi oikea määrä tilaa muistista, jolloin vältytään
    // uudelleenallokoinnilta, mikä johtaisi alkioiden jatkuvaan kopiointiin
    // uuteen suurempaan vektoriin ja hidastaisi ohjelman toimintaa turhaan.
    std::vector<BeaconID> beaconsAlphabetically;
    beaconsAlphabetically.reserve(beacons.size());

    for (const auto& [name, id] : beacons) {
        beaconsAlphabetically.push_back(id);
    }

    return beaconsAlphabetically;
}

std::vector<BeaconID> Datastructures::beacons_brightness_increasing()
{
    // Koska usealla majakalla voi olla sama kirkkaus, on hyödynnettävä multimap-tietorakennetta
    // normaalin map:n sijaan.
    std::multimap<int, BeaconID> brightnesses;

    // Lisätään alkiot map-tietorakenteeseen, joka automaattisesti järjestää ne suuruusjärjestyksen.
    for (const auto& [id, beacon] : beacons_) {
        brightnesses.emplace(beacon.brightness, id);
    }

    // Lisätään alkiot vektoriin funktion palauttamista varten.
    // Varataan vektorille valmiiksi oikea määrä tilaa muistista, jolloin vältytään
    // uudelleenallokoinnilta, mikä johtaisi alkioiden jatkuvaan kopiointiin
    // uuteen suurempaan vektoriin ja hidastaisi ohjelman toimintaa turhaan.
    std::vector<BeaconID> brightnessOrder;
    brightnessOrder.reserve(brightnesses.size());

    for (const auto& [name, id] : brightnesses) {
        brightnessOrder.push_back(id);
    }

    return brightnessOrder;
}

BeaconID Datastructures::min_brightness()
{
    // Tarkastetaan, onko majakoita tallennettuna.
    if (beacons_.empty()) {
        return NO_BEACON;
    }

    // Luodaan iteraattori sekä vertailumuuttuja, johon lopulta jää talteen tieto pienimmän
    // kirkkauden omaavasta majakasta.
    auto it = beacons_.begin();
    auto min_brightness = it;

    // Käydään kaikki (beacons_) majakat läpi ja verrataan niiden kirkkautta tallennetun
    // himmeimmän majakan kirkkauteen. Mikäli vertailtava majakka omaa himmeämmän valon,
    // se talletetaan uudeksi himmeimmäksi majakaksi.
    while (++it != beacons_.end()) {
        if (it->second.brightness < min_brightness->second.brightness) {
            min_brightness = it;
        }
    }

    return min_brightness->first;
}

BeaconID Datastructures::max_brightness()
{
    // Tarkastetaan, onko majakoita tallennettuna.
    if (beacons_.empty()) {
        return NO_BEACON;
    }

    // Luodaan iteraattori sekä vertailumuuttuja, johon lopulta jää talteen tieto suurimman
    // kirkkauden omaavasta majakasta.
    auto it = beacons_.begin();
    auto max_brightness = it;

    // Käydään kaikki (beacons_) majakat läpi ja verrataan niiden kirkkautta tallennetun
    // kirkkaimman majakan kirkkauteen. Mikäli vertailtava majakka omaa kirkkaamman valon,
    // se talletetaan uudeksi kirkkaimmaksi majakaksi.
    while (++it != beacons_.end()) {
        if (it->second.brightness > max_brightness->second.brightness) {
            max_brightness = it;
        }
    }

    return max_brightness->first;
}

std::vector<BeaconID> Datastructures::find_beacons(Name const& name)
{
    std::vector<BeaconID> beacons;

    // Käydään majakat läpi ja lisätään nimeä vastaavien majakoiden ID:t järjestystä varten.
    for (const auto& pair : beacons_) {
        if (pair.second.name == name) {
            beacons.push_back(pair.first);
        }
    }

    // Järjestetään majakat aakkosjärjestykseen.
    std::sort(beacons.begin(), beacons.end());

    return beacons;
}

bool Datastructures::change_beacon_name(BeaconID id, const Name& newname)
{
    // Tarjastetaan löytyykö annettua majakkaa tietorakenteesta.
    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return false;
    }

    // Nimetään majakka annetulla uudella nimellä.
    it->second.name = newname;
    return true;
}

bool Datastructures::add_lightbeam(BeaconID sourceid, BeaconID targetid)
{
    // Haetaan majakoista funktiolle annettua lähde- ja päätepistettä ja
    // tallennetaan ne iteraattoreihin.
    auto source = beacons_.find(sourceid);
    auto target = beacons_.find(targetid);

    // Tarkastetaan, onko annetuilla pisteillä olemassa majakkaa.
    // Jos edes toinen majakoista puuttuu, lopetetaan funktion suorittaminen.
    if (source == beacons_.end() || target == beacons_.end()) {
        return false;
    }

    // Tarkastetaan onko lähteellä jo olemassa valonsäde jollekin muulle majakalle.
    if (source->second.outgoing_ray.has_value()) {
        return false;
    }

    // Tallennetaan majakoille muistiin niistä lähtevä ja niihin saapuva valonsäde.
    source->second.outgoing_ray = targetid;
    target->second.incoming_rays.push_back(sourceid);

    return true;
}

std::vector<BeaconID> Datastructures::get_lightsources(BeaconID id)
{
    // Tallennetaan majakan tiedot iteraattoriin, jotta sen olemassaolo voidaan varmistaa.
    auto it = beacons_.find(id);

    if (it == beacons_.end()) {
        return {NO_BEACON};
    }

    // Haetaan majakkaan saapuvat valonsäteet ja tallennetaan lähettävien majakoiden
    // ID:t vektoriin järjestämistä varten.
    std::vector<BeaconID> lightSources = it->second.incoming_rays;
    std::sort(lightSources.begin(), lightSources.end());

    return lightSources;
}

std::vector<BeaconID> Datastructures::path_outbeam(BeaconID id)
{
    std::vector<BeaconID> path;

    // Haetaan majakan tiedot ja tallennetaan ne iteraattoriin.
    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return {NO_BEACON};
    }

    // Merkitään annettu majakka lähtöpisteeksi ja lähdetään käymään reittiä läpi
    // while-silmukalla. While-silmukka on tosi niin kauan, kun majakalta löytyy kohde valonsäteelle.
    BeaconID current_id = id;

    // Tehtävänannossa kohdassa add_lightbeam mainittiin, että valonsäde ei voi epäsuorasti osoittaa itseään.
    // Tästä syystä ei ole tarvetta tarkastella tilannetta, jossa valonsäde muodostaa silmukan ja while-silmukan
    // toistaminen ei loppuisi koskaan. Esimerkiksi A->B->C->A olisi tälläinen tilanne.
    while (true) {
        path.push_back(current_id);
        auto current_it = beacons_.find(current_id);

        // Tarkastetaan onko nykyisellä majakalla kohdetta valonsätelle. Mikäli näin ei ole,
        // valonsäteen reitti loppuu tähän ja silmukan suorittaminen loppuu.
        if (!current_it->second.outgoing_ray.has_value()) {
            break;
        }

        // Merkitään valonsäteen kohde nykyiseksi majakaksi, jotta se voidaan seuraavalla
        // kierroksella lisätä palautettavaan vektoriin sekä tehdä samat tarkastelut.
        current_id = current_it->second.outgoing_ray.value();
    }

    return path;
}

std::vector<BeaconID> Datastructures::path_inbeam_longest(BeaconID id)
{
    // Haetaan majakan tiedot ja tallennetaan ne iteraattoriin.
    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return {NO_BEACON};
    }

    // Tarkastetaan tuleeko majakkaan valonsäteitä, mikäli ei, palautetaan majakan ID.
    // Rekursiivisessa haussa tämä funktio päättää rekursion ja palauttaa ketjun viimeisen majakan.
    if (it->second.incoming_rays.empty()) {
        return {id};
    }

    std::vector<BeaconID> longestPath;

    // Käydään läpi kaikki majakkaan saapuvar valonsäteet.
    for (auto sourceID : it->second.incoming_rays) {
        // Käydään rekursiivisesti läpi jokaisen ketjuun kuuluvan majakan valonlähteet.
        // Rekursiivinen funktio toimii tässä hyvin, koska jokaisella "isäntämajakalla"
        // voi olla useampia valon lähettäjiä. Vektoriin tallentuu jokainen ketjuun kuuluva majakka.
        std::vector<BeaconID> path = path_inbeam_longest(sourceID);

        // Tarkastetaan onko saatu ketju pidempi kuin edellisiltä tarkasteluilta saatu pisin vektori.
        if (path.size() > longestPath.size()) {
            longestPath = path;
        }
    }

    // Lisätään vektoriin nykyinen ID. Kun rekursio purkautuu, tallentuu vektoriin aina
    // lähdemajakka ennen kohdemajakkaa.
    longestPath.push_back(id);

    return longestPath;
}

Color Datastructures::total_color(BeaconID id)
{
    // Haetaan majakan tiedot ja tallennetaan ne iteraattoriin.
    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return NO_COLOR; // majakkaa ei löydy
    }

    // Jos majakkaan ei tule valonsäteitä, on sen väri sama kuin sen oma väri.
    if (it->second.incoming_rays.empty()) {
        return it->second.color;
    }

    // Haetaan majakan omat värit
    int red = it->second.color.r;
    int green = it->second.color.g;
    int blue = it->second.color.b;
    // Majakan värin laskennassa pitää huomioida oman värin keskiarvo,
    // joten tarvitaan lukumuuttuja, joka pitää kirjaa majakoiden määrästä.
    int count = 1;

    // Käydään läpi kaikki majakkaan saapuvat valonsäteet
    for (const auto& sourceID : it->second.incoming_rays) {
        // Haetaan suoraan lähdemajakan tiedot, jotta voidaan lisätä valon
        // RGB arvot kohdemajakan arvoihin.
        const auto& source = beacons_.at(sourceID);
        red += source.color.r;
        green += source.color.g;
        blue += source.color.b;
        count++;
    }

    // Lasketaan kohdemajakan valon kokonaisväri.
    Color result;
    result.r = red / count;
    result.g = green / count;
    result.b = blue / count;

    return result;
}

bool Datastructures::add_fibre(Coord xpoint1, Coord xpoint2, Cost cost)
{
    // Tarkastetaan onko lähde ja päätepisteet samat.
    if (xpoint1 == xpoint2) {
        return false;
    }

    // Käydään läpi kaikki koordinaatista xpoint1 lähtevät yhteydet ja mikäli
    // jokin näistä johtaa jo xpoint2:een, yhteys on jo valmiiksi olemassa.
    for (auto const& connection : fibres_[xpoint1]) {
        if (connection.first == xpoint2) {
            return false;
        }
    }

    // Lisätään molempien majakoiden kuitutietoihin tieto yhteydestä.
    fibres_[xpoint1].push_back({xpoint2, cost});
    fibres_[xpoint2].push_back({xpoint1, cost});

    return true;
}

std::vector<Coord> Datastructures::all_xpoints()
{
    // unordered_set ei tallenna kopioita jo olemassa olevista majakoista,
    // jolloin arvojen läpikäynti on helpompaa vertailun tapahtuessa automaattisesti.
    std::unordered_set<Coord, CoordHash> allCoordinates;

    // Käydään läpi jokainen majakka ja tallennetaan sen koordinaatti sekä
    // kaikki koordinaatit, joihin kyseisestä majakasta lähtee valokuituja.
    for (auto const& [startingPoint, endPoint] : fibres_) {
        allCoordinates.insert(startingPoint);
        for (auto const& [coordinate, cost] : endPoint) {
            allCoordinates.insert(coordinate);
        }
    }

    // Tallennetaan arvot vektoriin, jotta ne voidaan palauttaa.
    std::vector<Coord> coordinates(allCoordinates.begin(), allCoordinates.end());

    // Järjestetään vektori aakkosjärjestykseen.
    std::sort(coordinates.begin(), coordinates.end());

    return coordinates;
}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord xpoint)
{
    // Haetaan majakan tiedot ja tallennetaan ne iteraattoriin. Jos majakkaa
    // ei löydy, palautetaan tyhjä vektori.
    auto it = fibres_.find(xpoint);
    if (it == fibres_.end()) {
        return {};
    }

    // Kopioidaan kohdepisteet ja kustannukset.
    std::vector<std::pair<Coord, Cost>> result = it->second;

    // Järjestetään kuidut aakkosjärjestykseen.
    std::sort(result.begin(), result.end());

    return result;
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres()
{
    // Tallennetaan jokainen kuituyhteys talteen. set-tietorakenne
    // pitää huolen siitä, että duplikaatteja ei synny.
    std::set<std::pair<Coord, Coord>> allFibres;

    // Käydään läpi kaikkien majakoiden väliset kuituyhteydet ja
    // tallennetaan ne listaan kaikista yhteyksistä.
    for (auto const& [start, neighbours] : fibres_) {
        for (auto const& [end, cost] : neighbours) {
            // minmax vertailee kuidun pisteitä ja asettaa pienemmän kuidun pisteen
            // aina ensimmäiseksi.
            auto [a, b] = std::minmax(start, end);
            allFibres.insert({a, b});
        }
    }

    // Siirretään kuituyhteydet set-tietorakenteesta vector-tietorakenteeseen.
    std::vector<std::pair<Coord, Coord>> connections;
    for (const auto& fibre : allFibres) {
        connections.push_back(fibre);
    }

    return connections;
}

bool Datastructures::remove_fibre(Coord xpoint1, Coord xpoint2)
{
    // Luodaan
    bool fibreFound = false;
    auto& startPoint = fibres_[xpoint1];

    // Etsitään löytyykö tietorakenteesta kuitu pisteien väliltä. Jos kuitu löytyy,
    // poistetaan se ja lisätää tieto sen löytymisestä (fibreFound = true).
    for (auto it = startPoint.begin(); it != startPoint.end(); ++it) {
        if (it->first == xpoint2) {
            startPoint.erase(it);
            fibreFound = true;
            break;
        }
    }

    auto& endPoint = fibres_[xpoint2];

    // Etsitään sama kuituyhteys toisesta pisteestä, jotta se poistuu molemmista majakoista.
    if(fibreFound) {
        for (auto it = endPoint.begin(); it != endPoint.end(); ++it) {
            if (it->first == xpoint1) {
                endPoint.erase(it);
                break;
            }
        }
    }

    return fibreFound;
}

void Datastructures::clear_fibres()
{
    // Tyhjennetään kaikki ohjelmaan tallennetut kuituverkot.
    fibres_.clear();
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord fromxpoint, Coord toxpoint)
{
    // Tarkastetaan, että molemmat pisteet löytyvät tietorakenteesta.
    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()) {
        return {};
    }

    // Kyseessä on BFS algoritmi, joten aluksi tulee alustaa algoritmin käyttämät muuttujat.
    // q pitää kirjaa läpikäytyjen solmujen koordinaateista. parent on rekonstruktio, joka pitää kirjaa kaikista
    // reittiin kuuluvista majakoista, jotta lopuksi on mahdollista muodostaa koko reitti. cost
    // pitää kirjaa reitistä samalla tavalla kuin parent eli tallentaa kustannuksen jokaiseen pisteeseen.
    std::queue<Coord> q;
    std::unordered_map<Coord, Coord, CoordHash> parent;
    std::unordered_map<Coord, Cost, CoordHash> costTo;

    q.push(fromxpoint);
    // Merkitään lähtöpiste itsensä vanhemmaksi ja sitä käytetään reitin lopetuskohtana.
    parent[fromxpoint] = fromxpoint;
    costTo[fromxpoint] = 0;

    // Tallennetaan tieto siitä, löytyikö reitti kohteeseen.
    bool routeFound = false;

    // Tarkastetaan, onko tutkittavaa jonoa vielä jäljellä sekä pidetään kirjaa, onko
    // kohdepiste jo löytynyt.
    while (!q.empty() && !routeFound) {
        // Käsitellään jonon vanhin alkio, jotta varmistutaan siitä, että piste saavutetaan ensimmäisen kerran.
        Coord current = q.front();
        // Poistetaan juuri käsitelty piste jonosta, jotta sitä ei käsitellä uudelleen.
        q.pop();

        // Käydään läpi kaikki nykyisestä pisteestä lähtevät kuidut (naapurit). Funktio tarkistaa, onko
        // naapuri jo käsitelty jotakin muuta reittiä tarkasteltaessa. Kun naapuri on käsitelty, se lisätään
        // parent-mappiin ja tästä naapurista tehdään seuraava tarkasteltava piste. Samalla muistiin tallennetaan
        // tämän reitin kustannus.
        for (auto const& [neighbor, edgeCost] : fibres_[current]) {
            if (parent.find(neighbor) == parent.end()) {
                parent[neighbor] = current;
                costTo[neighbor] = costTo[current] + edgeCost;
                // Tarkastetaan, onko naapuri se piste, johon funktiossa yritetään löytää tietä. Mikäli
                // näin on, lopetetaan reitin etsintä.
                if (neighbor == toxpoint) {
                    routeFound = true;
                    break;
                }
                // Lisätään piste reittiin, jotta se voidaan käydä läpi kokonaisuudessaan myöhemmin.
                q.push(neighbor);
            }
        }
    }

    // Jos reittiä ei löytynyt, palautetaan tyhjä vektori.
    if (!routeFound) return {}; // ei reittiä

    // Muodostetaan reitti takaperin, jotta reitti olisi vaaditulla tavalla alkaen halutusta pisteestä
    // ja päättyen pisteeseen "toxpoint".
    std::vector<std::pair<Coord, Cost>> path;
    Coord current = toxpoint;
    while (!(current == fromxpoint)) {
        path.push_back({current, costTo[current]});
        current = parent[current];
    }
    path.push_back({fromxpoint, 0});

    // Käännetään muodostettu vektori ympäri, jotta se on oikeassa muodossa esitetty.
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord fromxpoint, Coord toxpoint)
{
    // Tarkistetaan löytyykö alku- ja loppupiste tietorakenteesta.
    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()) {
        return {};
    }

    // Kyseessä on BFS algoritmi, joten aluksi tulee alustaa algoritmin käyttämät muuttujat.
    // q pitää kirjaa läpikäytyjen solmujen koordinaateista. parent on rekonstruktio, joka pitää kirjaa kaikista
    // reittiin kuuluvista majakoista, jotta lopuksi on mahdollista muodostaa koko reitti. cost
    // pitää kirjaa reitistä samalla tavalla kuin parent eli tallentaa kustannuksen jokaiseen pisteeseen.
    std::queue<Coord> q;
    std::unordered_map<Coord, Coord, CoordHash> parent;
    std::unordered_map<Coord, Cost, CoordHash> costTo;

    q.push(fromxpoint);
    // Merkitään lähtöpiste itsensä vanhemmaksi ja sitä käytetään reitin lopetuskohtana.
    parent[fromxpoint] = fromxpoint;
    costTo[fromxpoint] = 0;

    bool routeFound = false;

    // Tarkastetaan, onko tutkittavaa jonoa vielä jäljellä sekä pidetään kirjaa, onko
    // kohdepiste jo löytynyt.
    while (!q.empty() && !routeFound) {
        // Käsitellään jonon vanhin alkio, jotta varmistutaan siitä, että piste saavutetaan ensimmäisen kerran.
        Coord current = q.front();
        // Poistetaan juuri käsitelty piste jonosta, jotta sitä ei käsitellä uudelleen.
        q.pop();

        // Käydään läpi kaikki nykyisestä pisteestä lähtevät kuidut (naapurit). Funktio tarkistaa, onko
        // naapuri jo käsitelty jotakin muuta reittiä tarkasteltaessa. Kun naapuri on käsitelty, se lisätään
        // parent-mappiin ja tästä naapurista tehdään seuraava tarkasteltava piste. Samalla muistiin tallennetaan
        // tämän reitin kustannus.
        for (auto const& [neighbor, edgeCost] : fibres_[current]) {
            if (parent.find(neighbor) == parent.end()) {
                parent[neighbor] = current;
                costTo[neighbor] = costTo[current] + edgeCost;
                // Tarkastetaan, onko naapuri se piste, johon funktiossa yritetään löytää tietä. Mikäli
                // näin on, lopetetaan reitin etsintä.
                if (neighbor == toxpoint) {
                    routeFound = true;
                    break;
                }
                // Lisätään piste reittiin, jotta se voidaan käydä läpi kokonaisuudessaan myöhemmin.
                q.push(neighbor);
            }
        }
    }

    if (!routeFound) return {}; // ei reittiä

    // Muodostetaan reitti takaperin, jotta reitti olisi vaaditulla tavalla alkaen halutusta pisteestä
    // ja päättyen pisteeseen "toxpoint".
    std::vector<std::pair<Coord, Cost>> path;
    Coord current = toxpoint;
    while (!(current == fromxpoint)) {
        path.push_back({current, costTo[current]});
        current = parent[current];
    }
    path.push_back({fromxpoint, 0});

    // Käännetään muodostettu vektori ympäri, jotta se on oikeassa muodossa esitetty.
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord fromxpoint, Coord toxpoint)
{
    // Tarkistetaan löytyykö tietorakenteesta alku- ja loppupiste.
    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()) {
        return {};
    }

    // Luodaan prioriteettijono, jossa pienin kustannus on aina ensin.
    std::priority_queue<
        std::pair<Cost, Coord>,
        std::vector<std::pair<Cost, Coord>>,
        std::greater<std::pair<Cost, Coord>>
        > pq;

    // Luodaan tietorakenteet, joihin tallennetaan pienin kustannus sekä polun edelliseen solmuun.
    std::unordered_map<Coord, Cost, CoordHash> min_cost;
    std::unordered_map<Coord, Coord, CoordHash> parent;

    pq.push({0, fromxpoint});
    min_cost[fromxpoint] = 0;
    parent[fromxpoint] = fromxpoint;

    bool found = false;

    // Silmukka poimii prioriteettijonosta aina solmun, jonka kustannus on pienin.
    while (!pq.empty() && !found) {
        std::pair<Cost, Coord> top = pq.top();
        // Poistetaan prioriteettijonon päällimmäinen arvo.
        pq.pop();
        Cost current_cost = top.first;
        Coord current = top.second;

        // Jos poimittu solmu on haettu piste, lopetetaan silmukan suorittaminen.
        if (current == toxpoint) {
            found = true;
            break;
        }

        // Lasketaan uusi kustannus reitille.
        for (auto const& neighbor_pair : fibres_[current]) {
            Coord neighbor = neighbor_pair.first;
            Cost edge_cost = neighbor_pair.second;
            Cost new_cost = current_cost + edge_cost;

            if (min_cost.find(neighbor) == min_cost.end() || new_cost < min_cost[neighbor]) {
                min_cost[neighbor] = new_cost;
                parent[neighbor] = current;
                pq.push({new_cost, neighbor});
            }
        }
    }

    // Tarkistetaan, löytyikö reittiä.
    if (!found) return {};

    // Muodostetaan reitti takaperin, jotta reitti olisi vaaditulla tavalla alkaen halutusta pisteestä
    // ja päättyen pisteeseen "toxpoint".
    std::vector<std::pair<Coord, Cost>> path;
    Coord current = toxpoint;
    while (!(current == fromxpoint)) {
        path.push_back({current, min_cost[current]});
        current = parent[current];
    }
    path.push_back({fromxpoint, 0});

    // Käännetään muodostettu vektori ympäri, jotta se on oikeassa muodossa esitetty.
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord startxpoint)
{
    std::vector<Coord> path;
    std::unordered_set<Coord, CoordHash> visited;
    bool found = false;

    std::function<void(Coord, Coord)> dfs = [&](Coord current, Coord parent) {
        if (found) return;
        visited.insert(current);
        path.push_back(current);

        for (auto const& [neighbor, cost] : fibres_[current]) {
            if (neighbor == parent) continue;

            if (visited.find(neighbor) != visited.end()) {
                path.push_back(neighbor);
                found = true;
                return;
            }

            dfs(neighbor, current);
            if (found) return;
        }

        if (!found) path.pop_back();
    };

    dfs(startxpoint, startxpoint);

    if (!found) return {};

    return path;

}
