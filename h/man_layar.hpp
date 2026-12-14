#pragma once
#include <stack>
#include <memory>
#include <h/layar.hpp>

// Trigger warning: this files contains 'bah#sa ind#nes#a'

class Manage_Layar 
{
    public:
    Manage_Layar():
    di_tambah(false),
    di_ganti(false),
    di_hapus(false),
    di_hapusSemua(false)
    {}
    ~Manage_Layar(){}

    void Tambah(std::unique_ptr<Layar> layar_untuk_ditambah, bool ganti = false){
        di_tambah = true;
        the_layarBaru = std::move(layar_untuk_ditambah);
        di_ganti = ganti;
    }
    void Hapus () {
        di_hapus = true;
    }
    void HapusSemua (){
        di_hapusSemua = true;
        di_hapus = false ;
    }
    
    void ProsesLayar (){
        if (di_hapusSemua){
            while (!the_stack.empty())
            {
                the_stack.pop();
            }
            di_hapusSemua = false;
        }
        else if (di_hapus && (!the_stack.empty())){
            the_stack.pop();
            if (!the_stack.empty())
            {
                the_stack.top()->Start();
            }
            di_hapus = false;
        }
        if (di_tambah){
            if (di_ganti && (!the_stack.empty()))
            {
                the_stack.pop();
                di_ganti = false;
            }
            if (!the_stack.empty())
            {
                the_stack.top()->Pause();
            }
            the_stack.push(std::move(the_layarBaru));
            the_stack.top()->Init();
            the_stack.top()->Start();
            di_tambah = false;
        }
    }
    
    std::unique_ptr<Layar> &GetLayarTeratas(){
        return the_stack.top();
    }
    bool ApakahStackKosong() const {
        return the_stack.empty();
    }

    private:
    // need stack to maintain game after going into pause state. could've used vector, 
    // but since its LIFO might as well make use of the stack std header
    std::stack<std::unique_ptr<Layar>> the_stack;
    std::unique_ptr<Layar> the_layarBaru;

    bool di_tambah;
    bool di_ganti;
    bool di_hapus;
    bool di_hapusSemua;

};