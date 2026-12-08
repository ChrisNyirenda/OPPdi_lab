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

///////////////// new base class
class BaseSequence
{
private:
    string type;

public:
    static int count;
    int getCount()
    {
        cout << "the count is of objects created is : " << count << "\n ";
        return BaseSequence::count;
    };

    void setType(string newtype) { type = newtype; }
    void setData(string newData) { data = newData; }
    // constractor
    BaseSequence(string type, string data)
    {
        setType(type);
        setData(data);
        cout << "obj created\n ";
    }
    void printLength() const { cout << "The length of " << type << " is " << data.length() << endl; }
    virtual void describe()  const = 0 ; 
    virtual bool isValid() = 0 ; 
    // destractor
    virtual ~BaseSequence()
    {
        cout << "Base Seq object was destroyed\n ";
    }

protected:
    string data;
};
int BaseSequence::count = 0;

//////////////// dirived class
class DNASequence : public BaseSequence
{

public:
    DNASequence(string data) : BaseSequence("DNASequence", data)
    {
        BaseSequence::count += 1;
        cout << "dna OBJ created\n ";
    }

    void describe() const override
    {
        cout << "DNA sequence :" << data << "\n ";
    }
    bool isValid() override 
    {
        if (data.empty())
        {
            cout << "DNA " << data << " FALSE\n ";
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
            cout << "DNA " << data << " TRUE\n ";
            return true;
        }
        else
        {
            cout << "DNA " << data << " FALSE\n ";
            return false;
        }
    }
    virtual ~DNASequence()
    {
        count--;
        cout << "DNA Object was destroyed\n ";
    }
};

////////////////////
class RNASequence : public BaseSequence
{
public:
    RNASequence(string data) : BaseSequence("RNASequence", data)
    {
        BaseSequence::count += 1;
        cout << "RNA OBJ created ";
    }
    void describe() const override
    {
        cout << "RNA sequence : " << data << "\n ";
    }
    bool isValid() override 
    {
        if (data.empty())
        {
            cout << "RNA " << data << " FALSE\n ";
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
            cout << "RNA " << data << " TRUE\n ";
            return true;
        }
        else
        {
            cout << "RNA " << data << " FALSE\n ";
            return false;
        }
    }
      virtual ~RNASequence()
    {
        count--;
        cout << "RNA Object was destroyed\n ";
    }
};

class ProteinSequence : public BaseSequence
{
public:
    ProteinSequence(string data) : BaseSequence("ProteinSequence", data)
    {
        BaseSequence::count += 1;
        cout << "Protein OBJ created \n ";
    }

    void describe() const override
    {
        cout << "Protein sequence :" << data << "\n ";
    }

    bool isValid() override
    {
        if (data.empty())
        {
            cout << "Protein " << data << " FALSE\n ";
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
            cout << "Protein " << data << " TRUE\n ";
            return true;
        }
        else
       {
            cout << "Protein " << data << " FALSE\n ";
            return false;
        }
    }
    virtual ~ProteinSequence()
    {
        count--;
        cout << "Protein Object was destroyed\n ";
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
        cout << "isoform obj destroyed\n ";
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
    vector<BaseSequence*> SeqVector  ; 

    BaseSequence* s1 = new DNASequence("ACGTACGT");
    BaseSequence* s2 = new RNASequence("AUGGCUAG");
    BaseSequence* s3 = new ProteinSequence("MTAPQL");

    SeqVector.push_back(s1) ; 
    SeqVector.push_back(s2);
    SeqVector.push_back(s3); 

    SeqVector[0]->describe();
    SeqVector[1]->describe(); 
    SeqVector[2]->describe();

    SeqVector[0]->isValid();
    SeqVector[1]->isValid();
    SeqVector[2]->isValid();

    SeqVector[0]->printLength();
    SeqVector[1]->printLength();
    SeqVector[2]->printLength();

    SeqVector.erase(SeqVector.begin());
    SeqVector.erase(SeqVector.begin() + 1 ,SeqVector.begin() + 2 ) ;

    Isoform iso1(1, "TP53-201", "AUGGCCUAA");
    Isoform iso2(2, "TP53-202", "AUGGGAUAG");

    Gene gene("ENSG00000141510", "TP53", "chr17", 7668421, 7687490, '-');
    gene.addIsoform(iso1);
    gene.addIsoform(iso2);

    gene.describe() ; 







    return 0;
}