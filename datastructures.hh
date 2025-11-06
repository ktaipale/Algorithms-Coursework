// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <limits>
#include <source_location>
#include <optional>

// Type for beacon IDs
using BeaconID = std::string;
using Name = std::string;

// Return value for cases where required beacon was not found
BeaconID const NO_BEACON= "--NO_BEACON--";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "-- NO_NAME --";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for color (RGB)
struct Color
{
    int r = NO_VALUE;
    int g = NO_VALUE;
    int b = NO_VALUE;
};

// Equality and non-equality comparisons for Colors
inline bool operator==(Color c1, Color c2) { return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b; }
inline bool operator!=(Color c1, Color c2) { return !(c1==c2); }

// Return value for cases where color was not found
Color const NO_COLOR = {NO_VALUE, NO_VALUE, NO_VALUE};

// Type for light transmission cost (used only in the second assignment)
using Cost = int;

// Return value for cases where cost is unknown
Cost const NO_COST = NO_VALUE;

// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // A operations

    // Estimate of performance: O(1) (tai O(n))
    // Short rationale for estimate: unordered_map tallentaa alkiot hajautustauluun,
    // jossa haku ja lisäys tapahtuvat hajautusarvon perusteella keskimäärin
    // vakioajassa ilman koko rakenteen läpikäyntiä.
    bool add_beacon(BeaconID id, Name const& name, Coord xy, Color color);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map pitää muistissa tallennettujen alkioiden lukumäärää,
    // jolloin sen saa reaaliajassa ilman, että jokaista arvoa on käytävä läpi.
    int beacon_count();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy läpi jokaisen tallennetun majakan ja poistaa sen.
    void clear_beacons();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy läpi jokaisen tallennetun majakan ja tallettaa sen arvon vektoriin.
    std::vector<BeaconID> all_beacons();

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map tallentaa alkiot hajautustauluun,
    // jossa haku ja lisäys tapahtuvat hajautusarvon perusteella keskimäärin
    // vakioajassa ilman koko rakenteen läpikäyntiä.
    Name get_name(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map tallentaa alkiot hajautustauluun,
    // jossa haku ja lisäys tapahtuvat hajautusarvon perusteella keskimäärin
    // vakioajassa ilman koko rakenteen läpikäyntiä.
    Coord get_coordinates(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map tallentaa alkiot hajautustauluun,
    // jossa haku ja lisäys tapahtuvat hajautusarvon perusteella keskimäärin
    // vakioajassa ilman koko rakenteen läpikäyntiä.
    Color get_color(BeaconID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: std::sort algoritmi muodostuu kolmesta eri lajittelutekniikasta,
    // Quicksort, Insertionsort ja Heapsort. Näiden keskimääräinen tehokkuus on n log n.
    std::vector<BeaconID> beacons_alphabetically();

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: std::sort algoritmi muodostuu kolmesta eri lajittelutekniikasta,
    // Quicksort, Insertionsort ja Heapsort. Näiden keskimääräinen tehokkuus on n log n.
    std::vector<BeaconID> beacons_brightness_increasing();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Hakua tehdessä käydään kerran läpi kaikki beacons_ arvot.
    BeaconID min_brightness();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Hakua tehdessä käydään kerran läpi kaikki beacons_ arvot.
    BeaconID max_brightness();

    // Estimate of performance: O(log n) (Pahimmillaan (O(n log n))
    // Short rationale for estimate: Funktio käy läpi kaikki tietorakenteessa olevat alkiot, joka on O(n).
    // Nimien lajittelu on O(n log n), mutta todellisuudessa majakoita on harvoin useampia
    // kuin yksi samalla koordinaatilla.
    std::vector<BeaconID> find_beacons(Name const& name);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Alkion hakeminen hajautustaulusta ja
    // siihen arvon lisääminen on käytännössä reaaliaikaista.
    bool change_beacon_name(BeaconID id, Name const& newname);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Alkion hakeminen hajautustaulusta ja
    // siihen arvon lisääminen on käytännössä reaaliaikaista.
    bool add_lightbeam(BeaconID sourceid, BeaconID targetid);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: Funktio käy läpi kaikki tietorakenteessa olevat alkiot, joka on O(n).
    // Nimien lajittelu on O(n log n).
    std::vector<BeaconID> get_lightsources(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Hajautustaulussa alkioiden hakeminen on käytännössä reaaliaikaista.
    std::vector<BeaconID> path_outbeam(BeaconID id);

    // B operations

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy jokaisen majakan läpi yhden kerran
    std::vector<BeaconID> path_inbeam_longest(BeaconID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy läpi n kappaletta siihen tulevia valonsäteitä.
    Color total_color(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate:
    bool add_fibre(Coord xpoint1, Coord xpoint2, Cost cost);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy läpi kaikki pisteestä lähtevät kuidut ja tarkistaa
    // ettei kuitua ole jo olemassa.
    std::vector<Coord> all_xpoints();

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: Funktio lajittelee vektorin, jonka tehokkuus on n log(n).
    std::vector<std::pair<Coord, Cost>> get_fibres_from(Coord xpoint);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: set-tietorakenne tarkistaa aina, onko kyseistä alkiota
    // jo valmiiksi olemassa tietorakenteessa.
    std::vector<std::pair<Coord, Coord>> all_fibres();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio hakee vektorista arvoja, jolloin sen tehokkuus on O(n).
    bool remove_fibre(Coord xpoint1, Coord xpoint2);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Funktio käy läpi kaikki tallennetut kuituverkot ja poistaa ne.
    void clear_fibres();

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(n), missä n on kuitujen ja pisteiden määrä, parhaimmillaan O(1).
    // Short rationale for estimate: Funktio joutuu pahimmillaan käymään kaikki kuidut ja pisteet
    // läpi löytämättä reittiä. Parhaimmillaan reitti löytyy suoraan ensimmäisellä yrityksellä.
    std::vector<std::pair<Coord, Cost>> route_any(Coord fromxpoint, Coord toxpoint);

    // C operations

    // Estimate of performance: O(n), missä n on kuitujen ja pisteiden määrä, parhaimmillaan O(1).
    // Short rationale for estimate: Funktio joutuu pahimmillaan käymään kaikki kuidut ja pisteet
    // läpi löytämättä reittiä. Parhaimmillaan reitti löytyy suoraan ensimmäisellä yrityksellä.
    std::vector<std::pair<Coord, Cost>> route_least_xpoints(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: Funktiossa käydään läpi jokainen kuitu, joka on O(n). Sille suoritetaan
    // myös solmun lisäys ja poisto jonosta, joka on O(log n). Näistä yhdessä saadaan O(n log n).
    std::vector<std::pair<Coord, Cost>> route_fastest(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: Funktiossa käydään läpi jokainen kuitu, joka on O(n). Sille suoritetaan
    // myös solmun lisäys ja poisto jonosta, joka on O(log n). Näistä yhdessä saadaan O(n log n).
    std::vector<Coord> route_fibre_cycle(Coord startxpoint);

private:
    // Tietorakenteeseen tallennetaan majakan pakolliset tiedot eli nimi, koordinaatit, väri ja kirkkaus.
    // Tietorakenteeseen tallennetaan myös siihen tulevat valonsäteet ja siitä lähtevä valonsäde,
    // jotta niiden reittejä ja majakoiden välisiä yhteyksiä voidaan tarkastella.
    struct Beacon {
        Name name;
        Coord coordinates;
        Color color;
        int brightness;
        std::optional<BeaconID> outgoing_ray;
        std::vector<BeaconID> incoming_rays;
    };

    // unordered_map on valitty tietorakenteeksi, koska lisättyjen majakoiden järjestyksellä
    // ei ole ohjelman toiminnan kannalta merkitystä. Tämä kasvattaa ohjelman tehokkuutta
    // merkittävästi lisäyksiä ja hakuja tehdessä, koska on mahdollista käyttää hajautusarvoja/tauluja.
    std::unordered_map<std::string, Beacon> beacons_;

    // Koska avaimena on itsemääritelty Coord, on suoritettava hajautus valmiiksi annetulla
    // CoordHash hajautusfunktiolla, jotta ohjelma osaa tallettaa arvoja hajautustauluun.
    std::unordered_map<Coord, std::vector<std::pair<Coord, Cost>>, CoordHash> fibres_;


};

#endif // DATASTRUCTURES_HH
