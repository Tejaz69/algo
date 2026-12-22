class trienode{
    public:
        unordered_map<char,unique_ptr<trienode>> children;
        bool isend=false;
};
class trie{
    unique_ptr<trienode> root;
    const trienode* find(const string& prefix) const{
        const trienode* node=root.get();
        for(char ch:prefix){
            auto it=node->children.find(ch);
            if(it==node->children.end()) return nullptr;
            node=it->second.get();
        }
        return node;
    }
    void collect(const trienode* node,string& path,vector<string>& out) const{
        if(node->isend) out.push_back(path);
        for(const auto& [ch,child]:node->children){
            path.push_back(ch);
            collect(child.get(),path,out);
            path.pop_back();
        }
    }
    bool remove(trienode* node,const string& word,size_t depth){
        if(depth==word.size()){
            if(!node->isend)return false;
            node->isend=false;
            return node->children.empty();
        }
        auto it=node->children.find(word[depth]);
        if(it==node->children.end()) return false;
        bool deletechild=remove(it->second.get(),word,depth+1);
        if(deletechild) node->children.erase(it);
        return deletechild && !node->isend && node->children.empty();
    }

    public:
        trie() : root(make_unique<trienode>()) { }
        void insert(const string& word) {
            trienode* node=root.get();
            for(char ch:word) {
                auto& next=node->children[ch];
                if (!next) next=make_unique<trienode>();
                node=next.get();
            }
            node->isend=true;
        }
        bool search(const string& word) const {
            const trienode* node=find(word);
            return node&&node->isend;
        }
        bool startswith(const string& prefix) const {
            return find(prefix)!=nullptr;
        }
        vector<string> autocomplete(const string& prefix) const {
            vector<string> out;
            const trienode* node=find(prefix);
            if (node) {
                string path=prefix;
                collect(node,path,out);
            }
            return out;
        }
        void erase(const string& word) {
            remove(root.get(),word,0);
        }
};
