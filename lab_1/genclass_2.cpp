#include <iostream>
#include <string>
#include <vector>
#include <utility>
using namespace std;
//constractor/destructor method lab2
class Protein {
private:
    string id; 
    string name;
    string sequence;

public:
    void setId(string Newid) { id = Newid; }
    void setName(string Newname) { name = Newname; }
    void setSequence(string Newsequence) { sequence = Newsequence; }
    string getId() const { return id; }
    string getName() const { return name; }
    string describe() const { return "protein " + name + " " + sequence; }
    //constractor
    Protein(string id, string name, string sequence){
        setId(id); setName(name); setSequence(sequence);};
}; 

class BaseSequence {
private : 
    string type ; 
public : 
    void setType(string newtype){ type = newtype  ; } 
    void setData(string newData){ data = newData ; }
    //constractor
    BaseSequence(string type , string data) {
        setType(type) ; 
        setData(data) ; 
        cout<< "obj created" ; 
    }
  void printLength() const {cout << "The length of " << type << " is " << data.length() << endl;}
  void describe() const {cout << "Type: " << type << " | Data: " << data << endl;}
  //destractor
  ~Sequence(){cout << "obj destroyed" ; } 

   protected :
    string data ; 
   

};

Class DNA: Class BaseSequence  {

}

class Isoform{ 
private :   
    Sequence Seq; 
    int id ; 
    string name ; 
public : 
//constractor
  Isoform(int isoformId, string isoformName, string type, string data) 
        : Seq(move(type), move(data)),   
          id(isoformId),                          
          name(std::move(isoformName)) {cout<< "Obj created"  ; }

    void describe() const { 
        cout << "Isoform ID: " << id << " | Name: " << name << "type" ; 
        Seq.describe() ; }
    //destractor 
    ~Isoform() {
        cout << "isoform obj destroyed\n";
    }
};      

class Gene {
private:
    string id;
    string name;
    string chrom; 
    int start; 
    int end;
    char strand;
    vector<Isoform> isoforms  ; 

public: 
    void setId(string Newid) { id = Newid; }
    void setName(string Newname) { name = Newname; }
    void setChrom(string Newchrom) { chrom = Newchrom; }
    void setStart(int Newstart) { start = Newstart; }
    void setEnd(int Newend) { end = Newend; }
    void setStrand(char Newstrand) { strand = Newstrand; }
    void addIsoform(Isoform isoform) {

        isoforms.push_back(isoform); 
    }
    void printIsoforms() const {
        for (const auto& iso : isoforms) {
            iso.describe();
        }
    }
    Gene(string id, string name, string chrom, int start,  int end, char strand) {
        setId(id);
        setName(name);
        setChrom(chrom);
        setStart(start);
        setEnd(end);
        setStrand(strand);
    }
    void describe() const {
        cout << "Gene " << name << " (" << chrom << ":" << to_string(start) << "-" << to_string(end) << "," << strand << ")" << endl;
        size_t i = 0;
        while (i < isoforms.size()) {
            isoforms[i].describe();
            i++;
        }
    }
}; 


int main() {
    // definening objs
    vector<Protein> proteinList;
    vector<Gene> geneList;
    Protein probj1("ESP4321" ,"PTEN" , "WPOITITITI" ) ; 
    Gene gobj2("GENE1234", "BRCA1", "chr17", 43044295, 43125482, '+');

    // test Sequence standalone
    Sequence seq1("DNA", "ATGCGATACG");
    cout << endl;
    seq1.describe();
    seq1.printLength();
    seq1.setData("ATGCGATACGTTTT");
    seq1.printLength();

    // test Isoform & adding isoforms to Gene
    Isoform iso1(101, "BRCA1-201", "mRNA", "AUGGAUUUAUCUGCUCUUCGC");
    cout << endl;
    Isoform iso2(102, "BRCA1-202", "mRNA", "AUGGAUUUAUCUGCU");
    cout << endl;

    gobj2.addIsoform(iso1);
    gobj2.addIsoform(iso2);

    // test Protein setters/getters
    Protein probj2("ESP9999", "TEMP", "MKTLL");
    probj2.setName("TP53");
    probj2.setSequence("MEEPQSDPSVEPPLSQETFSDLWKLLPENN");

    proteinList.push_back(probj1);
    proteinList.push_back(probj2);
    geneList.push_back(gobj2);
    cout<<"\n"<<"......" <<"\n"; // mpakaliko test na eimaste sigouroi 
    gobj2.describe() ; 
    cout<<"......"<<"\n" ;
    return 0;
}