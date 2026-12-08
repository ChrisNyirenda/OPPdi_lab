#include <iostream>
#include <string>
#include <vector>
#include <utility>
using namespace std;
// constractor/destructor method lab2
class Protein
{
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
    // constractor
    Protein(string id, string name, string sequence)
    {
        setId(id);
        setName(name);
        setSequence(sequence);
    };
};

///////////////// new base abstract class
class Sequence
{
private:
    string type;

public:
    static int count;
    int getCount()
    {
        cout << "the count is of objects created is : " << count << " \n \n ";
        return Sequence::count;
    };

    void setType(string newtype) { type = newtype; }
    void setData(string newData) { data = newData; }
    // constractor
    Sequence(string type, string data)
    {
        setType(type);
        setData(data);
        cout << "obj created \n \n ";
    }
    void length() const { cout << "The length of " << type << " is " << data.length() << endl; }
    // Pure Virtual 
    virtual void describe()  const = 0 ; 
    virtual bool isValid() = 0 ; 
    // destractor

    virtual ~Sequence()
    {
        cout << "Base Seq object was destroyed \n \n ";
    }

protected:
    string data;
};
// initializing  the value to 0
int Sequence::count = 0;

//////////////// dirived class


class DNASequence : public Sequence
{

public:
    // constractor 
    DNASequence(string data) : Sequence("DNASequence", data)
    {
        Sequence::count += 1;
        cout << "dna OBJ created \n \n ";
    }

    // describe method override 
    void describe() const override
    {
        cout << "DNA sequence :" << data << " \n \n ";
    }

    // is Valid mathod override
    bool isValid() override 
    {
        if (data.empty())
        {
            cout << "DNA " << data << " FALSE \n \n ";
            return false;
        }
        char arr[4] = {'A', 'C', 'G', 'T'};
        int i = 0;
        int status;
        int invalidCount = 0;
        while (data[i] != '\0')
        {
            status = 1;
            for (int j = 0; j < 4; j++)
            {
                if (data[i] == arr[j])
                {
                    status = 0;
                }
            }
            invalidCount += status;
            i++;
        }
        if (invalidCount == 0)
        {
            cout << "DNA " << data << " TRUE \n \n ";
            return true;
        }
        else
        {
            cout << "DNA " << data << " FALSE \n \n ";
            return false;
        }
    }
    ~DNASequence() override 
    {
        count--;
        cout << "DNA Object was destroyed \n \n ";
    }
};

////////////////////
class RNASequence : public Sequence
{
public:
    // constracor
    RNASequence(string data) : Sequence("RNASequence", data)
    {
        Sequence::count += 1;
        cout << "RNA OBJ created ";
    }
    //override the functions 
    void describe() const override
    {
        cout << "RNA sequence : " << data << " \n \n ";
    }
    bool isValid() override 
    {
        if (data.empty())
        {
            cout << "RNA " << data << " FALSE \n \n ";
            return false;
        }
        char arr[4] = {'A', 'C', 'G', 'U'};
        int i = 0;
        int status;
        int invalidCount = 0;
        while (data[i] != '\0')
        {
            status = 1;
            for (int j = 0; j < 4; j++)
            {
                if (data[i] == arr[j])
                {
                    status = 0;
                }
            }
            invalidCount += status;
            i++;
        }
        if (invalidCount == 0)
        {
            cout << "RNA " << data << " TRUE \n \n ";
            return true;
        }
        else
        {
            cout << "RNA " << data << " FALSE \n \n ";
            return false;
        }
    }
    ~RNASequence() override
    {
        count--;
        cout << "RNA Object was destroyed \n \n ";
    }
};

class ProteinSequence : public Sequence
{
public:
    ProteinSequence(string data) : Sequence("ProteinSequence", data)
    {
        Sequence::count += 1;
        cout << "Protein OBJ created  \n \n ";
    }

    void describe() const override
    {
        cout << "Protein sequence :" << data << " \n \n ";
    }

    bool isValid() override
    {
        if (data.empty())
        {
            cout << "Protein " << data << " FALSE \n \n ";
            return false;
        }

        static constexpr char validAminoAcids[20] = {
            'G', 'A', 'V', 'L', 'I', 'T', 'S', 'M', 'C', 'P',
            'F', 'Y', 'W', 'H', 'K', 'R', 'D', 'E', 'N', 'Q'};
        constexpr size_t arrSize = sizeof(validAminoAcids) / sizeof(validAminoAcids);
        int invalidCount = 0;
        for (size_t i = 0; i < data.size(); ++i)
        {
            int status = 1;
            for (size_t j = 0; j < arrSize; ++j)
            {
                if (data[i] == validAminoAcids[j])
                {
                    status = 0;
                    break;
                }
            }
            invalidCount += status;
        } 

        if (invalidCount == 0)
        {
            cout << "Protein " << data << " TRUE \n \n ";
            return true;
        }
        else
       {
            cout << "Protein " << data << " FALSE \n \n ";
            return false;
        }
    }
    ~ProteinSequence() override
    {
        count--;
        cout << "Protein Object was destroyed \n \n ";
    }
};

class Isoform
{
private:
    RNASequence rna;
    int id;
    string name;

public:
    // constractor

    Isoform(int isoformId, string isoformName, string data) : rna(std::move(data)), id(isoformId), name(std::move(isoformName))
    {
        cout << "Obj created";
    }

    bool isValid() {
    return rna.isValid();
    }  

    void describe() const
    {
        cout << "Isoform ID: " << id << " | Name: " << name << "type";
        rna.describe();
    }
    // destractor
    ~Isoform()
    {
        cout << "isoform obj destroyed \n \n ";
    }
};

class Gene
{
private:
    string id;
    string name;
    string chrom;
    int start;
    int end;
    char strand;
    vector<Isoform> isoforms;

public:
    void setId(string Newid) { id = Newid; }
    void setName(string Newname) { name = Newname; }
    void setChrom(string Newchrom) { chrom = Newchrom; }
    void setStart(int Newstart) { start = Newstart; }
    void setEnd(int Newend) { end = Newend; }
    void setStrand(char Newstrand) { strand = Newstrand; }
    void addIsoform(Isoform isoform)
    {

        isoforms.push_back(isoform);
    }
    void printIsoforms() const
    {
        for (const auto &iso : isoforms)
        {
            iso.describe();
        }
    }
    Gene(string id, string name, string chrom, int start, int end, char strand)
    {
        setId(id);
        setName(name);
        setChrom(chrom);
        setStart(start);
        setEnd(end);
        setStrand(strand);
    }
    void describe() const
    {
        cout << "Gene " << name << " (" << chrom << ":" << to_string(start) << "-" << to_string(end) << "," << strand << ")" << endl;
        size_t i = 0;
        while (i < isoforms.size())
        {
            isoforms[i].describe();
            i++;
        }
    }
};

int main()
{   
    vector<Sequence*> SeqVector  ; 
    
    // i created the objects using the pointer method 
    Sequence* s1 = new DNASequence("ACGTACGT");
    Sequence* s2 = new RNASequence("AUGGCUAG");
    Sequence* s3 = new ProteinSequence("MTAPQL");

    // inserting the objects into the vector    
    SeqVector.push_back(s1) ; 
    SeqVector.push_back(s2);
    SeqVector.push_back(s3); 

    // using the describe function for each object using the pointer 
    SeqVector[0]->describe();
    SeqVector[1]->describe(); 
    SeqVector[2]->describe();

    // same thing but with the isvalid 
    SeqVector[0]->isValid();
    SeqVector[1]->isValid();
    SeqVector[2]->isValid();

    // and at last with the pring length
    SeqVector[0]->length();
    SeqVector[1]->length();
    SeqVector[2]->length();

    // testint the get count method 
    s3->getCount();

    // deleting the objects from the vector 

   for (size_t i = 0; i < SeqVector.size(); ++i) {
    // just to test the proccess
    //SeqVector[i]->describe();
    //cout << "got deleted\n" 
    delete SeqVector[i];
    SeqVector[i] = nullptr;
    }


    Isoform iso1(1, "TP53-201", "AUGGCCUAA");
    Isoform iso2(2, "TP53-202", "AUGGGAUAG");

    Gene gene("ENSG00000141510", "TP53", "chr17", 7668421, 7687490, '-');
    gene.addIsoform(iso1);
    gene.addIsoform(iso2);

    gene.describe() ; 

    s3->getCount() ; 
    





    return 0;
}