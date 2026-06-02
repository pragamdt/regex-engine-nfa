#include <bits/stdc++.h>
using namespace std;
const char nline = '\n';

int priority(char op) {
    switch(op) {
        case '*': return 4;
        case '.': return 3;
        case '|': return 2;
        case '(': return 1;
        default:  return 0;
    }
}

bool myisalpha(char c)
{
    //returns true for all characters other than the 7 reserved characters which hold specific value in the program
    return !(c == 33 || c == 35 || c == 40 || c == 41 || c == 42 || c == 46 || c == 124);
}

bool prec(char a, char b)
{
    return priority(a)>priority(b);
}

vector<char> makeit(vector<char>&inp)
{
    vector<char>sya;
    stack<char>op;
    int ptr = 0;
    while(ptr < inp.size())
    {
        if(myisalpha(inp[ptr]) == true) sya.push_back(inp[ptr]);
        else if(inp[ptr] == '(') op.push(inp[ptr]);
        else if(inp[ptr] == ')')
        {
            while(op.top() != '(')
            {
                sya.push_back(op.top());
                op.pop();
            }
            op.pop();
        }
        else{
            if(op.size() == 0) op.push(inp[ptr]);
            else{
                if(prec(inp[ptr], op.top()) == true) op.push(inp[ptr]);
                else
                {
                    while(op.size() != 0 && !prec(inp[ptr], op.top()))
                    {
                        sya.push_back(op.top());
                        op.pop();
                    }
                    op.push(inp[ptr]);
                }
            }
        }
        ptr++;
    }
    return sya;
}

struct state{
    char me;
    state* next1;
    state* next2;
    state(char inp)
    {
        me = inp;
        next1 = NULL;
        next2 = NULL;
    }
};

struct fragment{
    state* start;
    state* end;
    fragment(state* p1, state* p2)
    {
        start = p1;
        end = p2;
    }
};

fragment addstates(fragment f1, fragment f2)
{
    f1.end->next1 = f2.start;
    f1.end = f2.end;
    return f1;
}

fragment kstarstates(fragment f1)
{
    state* tmp = new state('#'), *ep1 = new state('#'), *ep2 = new state('#');
    ep1->next1 = f1.start;
    ep1->next2 = tmp;
    f1.end->next1 = f1.start;
    f1.end->next2 = ep2;
    tmp->next1 = ep2;
    fragment ftmp(ep1, ep2);
    return ftmp;
}

fragment orstates(fragment f1, fragment f2)
{
    state *ep1 = new state('#'), *ep2 = new state('#');
    ep1->next1 = f1.start;
    ep1->next2 = f2.start;
    f1.end->next1 = ep2;
    f2.end->next1 = ep2;
    fragment ftmp(ep1, ep2);
    return ftmp;
}

fragment buildg(vector<char>&sya)
{
    stack<fragment>s;
    int ptr = 0;
    while(ptr < sya.size())
    {
        if(myisalpha(sya[ptr]) == true)
        {
            state* tmp = new state(sya[ptr]);
            fragment ftmp(tmp, tmp);
            s.push(ftmp); 
        }
        else if(sya[ptr] == '*')
        {
            fragment ttop1 = s.top();
            s.pop();
            s.push(kstarstates(ttop1));
        }
        else
        {
            fragment ttop1 = s.top();
            s.pop();
            fragment ttop2 = s.top();
            s.pop();
            if(sya[ptr] == '.')s.push(addstates(ttop2, ttop1));
            else /*if(sya[ptr] == '|')*/ s.push(orstates(ttop1, ttop2));
        }
        ptr++;
    }
    return s.top();
}

void gotit(vector<char>&final)
{
    static bool usedornot = false;
    if(final.size() == 1 && final[0] == '*')
    {
        if(!usedornot) cout << "No match found" << endl;
        return;
    }
    usedornot = true;
    cout << "Found a segment: ";
    for(int i = 0; i < final.size(); i++) if(final[i] != '#') cout << final[i];
    cout << nline;
}

void runbfs(string txt, fragment myg)
{
    // cout << "I came here" << endl;
    deque<pair<state*, vector<char>>>currpos;
    for(int i = 0; i < txt.size(); i++)
    {
        set<state*>vis;
        //if(currpos.size() == 0)
        {
            vector<char>tmp = {(myg.start)->me};
            currpos.push_back({myg.start, tmp});
        }
        int times = currpos.size();
        while(times--)
        {
            // cout << "times" << endl; 
            pair<state*, vector<char>> ttop = currpos.front();
            currpos.pop_front();
            if(vis.find(ttop.first) != vis.end()) continue; // I found that the current node has already been visited under this character cycle
        
            vis.insert(ttop.first);
            if(ttop.first->me == txt[i])
            {
                // cout << "txt match" << endl;
                ttop.second.push_back(txt[i]);
                if(ttop.first->next1 != NULL)
                {
                    if((ttop.first->next1)->me == '!') gotit(ttop.second);
                    else currpos.push_back({ttop.first->next1, ttop.second});
                } 
                if(ttop.first->next2 != NULL)
                {
                    if((ttop.first->next2)->me == '!') gotit(ttop.second);
                    else currpos.push_back({ttop.first->next2, ttop.second});
                }
            }
            else if(ttop.first->me == '#')
            {
                if(ttop.first->next1 != NULL){
                    if((ttop.first->next1)->me == '!') gotit(ttop.second);
                    else{currpos.push_front({ttop.first->next1, ttop.second}); times++;}
                }
                if(ttop.first->next2 != NULL){
                    if((ttop.first->next2)->me == '!') gotit(ttop.second);
                    else{currpos.push_front({ttop.first->next2, ttop.second});times++;}
                }                
            }
        }
    }

    //looking ino the leftover currpos to find '#' after input string has been completely read
    set<state*>vis;
    int times = currpos.size();
    while(times--)
    {
        pair<state*, vector<char>>ttop = currpos.front();
        currpos.pop_front();
        if(vis.find(ttop.first) != vis.end()) continue; // I found that the current node has already been visited under this character cycle
        vis.insert(ttop.first);
        if(ttop.first->me == '#')
        {
            if(ttop.first->next1 != NULL && (ttop.first->next1)->me == '!') gotit(ttop.second);
            else if(ttop.first->next1 != NULL && (ttop.first->next1)->me == '#'){currpos.push_front({ttop.first->next1, ttop.second}); times++;}
            if(ttop.first->next2 != NULL && (ttop.first->next2)->me == '!') gotit(ttop.second);
            else if(ttop.first->next2 != NULL && (ttop.first->next2)->me == '#'){currpos.push_front({ttop.first->next2, ttop.second}); times++;}
        }
    }
}

int main(int argc, char** argv)
{   
    //checking input
    if(argc != 3)
    {
        cout << "Input not provided correctly" << endl;
        exit(0);
    }

    vector<char>p;
    p.push_back('(');
    for(int i = 0; i < strlen(argv[1]); i++) p.push_back(argv[1][i]);
    p.push_back(')');
    vector<char>inp;
    inp.push_back(p[0]);

    //inserting .
    for(int i = 1; i < p.size(); i++)
    {
        if(myisalpha(p[i]) == true ){
            if(myisalpha(p[i-1]) == true || p[i-1] == '*' || p[i-1] == ')') inp.push_back('.');
            inp.push_back(p[i]);
        }
        else if(p[i] == '(')
        {
            if(p[i-1] == '(') inp.push_back(p[i]);
            else if(p[i-1] == '|') inp.push_back(p[i]);
            else{
                inp.push_back('.');
                inp.push_back(p[i]);
            }
        }
        else if(p[i] == '*') inp.push_back(p[i]);
        else if(p[i] == '|') inp.push_back(p[i]);
        else if(p[i] == ')') inp.push_back(p[i]);
        else{cout << "Unidentified charater " << p[i]  << " found in input" << endl; exit(0);}
    }

    vector<char>sya = makeit(inp);
    if(sya.size() == 0)
    {
        cout << "You have not given any input" << endl;
        exit(0);
    }

    fragment myg = buildg(sya);
    state* last = new state('!');
    myg.end->next1 = last;
    myg.end = last;
    if(myg.start->me != '#')
    {
        state* fst = new state('#');
        fst->next1 = myg.start;
        myg.start = fst;
    }

    // I got my fragment containing the first and the last state of my graph
    string filename = argv[2];
    ifstream fptr(filename);
    if(!fptr.is_open())
    {
        cout << "There is an error opening this file, provide a valid file" << endl;
        exit(0);
    }
    string line;
    while(getline(fptr, line)) runbfs(line, myg);

    //for printing no match found
    vector<char>nothing_found_check = {'*'};
    gotit(nothing_found_check);
}