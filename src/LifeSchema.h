#pragma once
#include "RackSchema.h"
#include <array>
#include <cstddef>
namespace anks {
// Reglages des modules de « vie » (1.12) : DERIVE et BANDE, puis KICK (1.12.3).
// Tableau separe des modules legers : les numeros des macros deja enregistres ne bougent pas.
enum LifeField : int {
    dr_amount,
    dr_speed,
    dr_character,
    dr_pitch,
    dr_modules,
    dr_start,
    dr_spread,
    tp_push,
    tp_warmth,
    tp_speed,
    tp_wow,
    tp_flutter,
    tp_hiss,
    tp_bass,
    tp_worn,
    kk_tune,
    kk_sweep,
    kk_time,
    kk_curve,
    kk_decay,
    kk_click,
    bb_clock,
    bb_rate,
    bb_depth,
    bb_stages,
    bb_feedback,
    bb_tone,
    fl_hp,
    fl_lp,
    fl_hs,
    fl_ls,
    fl_freq,
    fl_cut,
    ex_src,
    ex_bpm,
    ex_mask,
    ex_fixed,
    ex_freq,
    ex_loop,
    ex_link,
    be_n,
    be_hz,
    be_fb,
    be_cut,
    be_rate,
    be_depth,
    be_tail,
    be_lock,
    bo_vol,
    bo_shape,
    bo_hp,
    bo_lp,
    bo_space,
    lifeFieldCount
};
// Groupes 25 et 26 = Module::Drift et Module::Tape (voir RackTypes.h ;
// ce fichier est inclus avant la declaration des noms).
inline constexpr int lifeDriftGroup = 25;
inline constexpr int lifeTapeGroup = 26;
// Groupe 27 = Module::Kick (1.12.3), reglages ajoutes en fin de tableau.
inline constexpr int lifeKickGroup = 27;
// Groupes 28 et 29 = Module::Control1 et Module::Control2 (1.14.0) : aucun reglage propre, ils pilotent
// les reglages du chassis affiches sur leur ecran.
inline constexpr int BbdExciterGroup = 32;
inline constexpr int BbdEngineGroup = 33;
inline constexpr int BbdOutGroup = 34;
inline constexpr int bbdGroup = 30, filterLabGroup = 31;
inline constexpr int lifeControl1Group = 28, lifeControl2Group = 29;
inline constexpr std::array<RackField, lifeFieldCount> lifeFields{{
    {"dr_amount", "Quantite", 0.0f, 1.0f, 0.001f, 0.3f, lifeDriftGroup, 0.5f},
    {"dr_speed", "Vitesse s", 0.5f, 30.0f, 0.01f, 5.0f, lifeDriftGroup, 0.4f},
    {"dr_character", "Caractere", 0.0f, 2.0f, 1.0f, 2.0f, lifeDriftGroup, 1.0f},
    {"dr_pitch", "Hauteur cents", 0.0f, 50.0f, 0.01f, 10.0f, lifeDriftGroup, 0.5f},
    {"dr_modules", "Modules", 0.0f, 1.0f, 0.001f, 0.3f, lifeDriftGroup, 0.5f},
    {"dr_start", "Depart aleatoire", 0.0f, 1.0f, 0.001f, 1.0f, lifeDriftGroup, 1.0f},
    {"dr_spread", "Ecart entre voix", 0.0f, 1.0f, 0.001f, 0.6f, lifeDriftGroup, 1.0f},
    {"tp_push", "Pousser dB", -12.0f, 18.0f, 0.01f, 0.0f, lifeTapeGroup, 1.0f},
    {"tp_warmth", "Chaleur", 0.0f, 1.0f, 0.001f, 0.3f, lifeTapeGroup, 1.0f},
    {"tp_speed", "Vitesse bande", 0.0f, 3.0f, 1.0f, 2.0f, lifeTapeGroup, 1.0f},
    {"tp_wow", "Wow", 0.0f, 1.0f, 0.0001f, 0.05f, lifeTapeGroup, 0.35f},
    {"tp_flutter", "Flutter", 0.0f, 1.0f, 0.0001f, 0.05f, lifeTapeGroup, 0.35f},
    {"tp_hiss", "Souffle", 0.0f, 1.0f, 0.001f, 0.05f, lifeTapeGroup, 0.4f},
    {"tp_bass", "Grave intact", 0.0f, 1.0f, 1.0f, 1.0f, lifeTapeGroup, 1.0f},
    {"tp_worn", "Abime", 0.0f, 1.0f, 0.001f, 0.0f, lifeTapeGroup, 0.5f},
    {"kk_tune", "Accord demi-tons", -24.0f, 24.0f, 0.01f, 0.0f, lifeKickGroup, 1.0f},
    {"kk_sweep", "Balayage demi-tons", 0.0f, 48.0f, 0.01f, 30.0f, lifeKickGroup, 1.0f},
    {"kk_time", "Temps de chute ms", 5.0f, 200.0f, 0.1f, 45.0f, lifeKickGroup, 0.5f},
    {"kk_curve", "Courbe", 0.0f, 1.0f, 0.001f, 0.5f, lifeKickGroup, 1.0f},
    {"kk_decay", "Longueur ms", 50.0f, 2000.0f, 1.0f, 350.0f, lifeKickGroup, 0.4f},
    {"kk_click", "Clic", 0.0f, 1.0f, 0.001f, 0.2f, lifeKickGroup, 1.0f},
    {"bb_clock", "Horloge kHz", 1.0f, 200.0f, 0.001f, 8.0f, bbdGroup, 0.27f},
    {"bb_rate", "LFO Hz", 0.02f, 30.0f, 0.001f, 0.27f, bbdGroup, 0.25f},
    {"bb_depth", "LFO %", 0.0f, 85.0f, 0.01f, 0.0f, bbdGroup, 0.45f},
    {"bb_stages", "Etages", 128.0f, 4096.0f, 2.0f, 1024.0f, bbdGroup, 1.0f},
    {"bb_feedback", "Retour", -0.9999f, 0.9999f, 0.0001f, 0.0f, bbdGroup, 1.0f},
    {"bb_tone", "Retour Hz", 100.0f, 20000.0f, 1.0f, 2400.0f, bbdGroup, 0.3f},
    {"fl_hp", "Coupe-bas Hz", 10.0f, 8000.0f, 1.0f, 40.0f, filterLabGroup, 0.28f},
    {"fl_lp", "Coupe-haut Hz", 80.0f, 20000.0f, 1.0f, 8000.0f, filterLabGroup, 0.4f},
    {"fl_hs", "Pente bas x12", 1.0f, 4.0f, 1.0f, 2.0f, filterLabGroup, 1.0f},
    {"fl_ls", "Pente haut x12", 1.0f, 4.0f, 1.0f, 2.0f, filterLabGroup, 1.0f},
    {"fl_freq", "Creux Hz", 30.0f, 18000.0f, 1.0f, 1200.0f, filterLabGroup, 0.32f},
    {"fl_cut", "Creux dB", -24.0f, 0.0f, 0.1f, 0.0f, filterLabGroup, 1.0f},
    {"ex_src", "Source", 0.0f, 4.0f, 1.0f, 0.0f, BbdExciterGroup, 1.0f},
    {"ex_bpm", "BPM", 30.0f, 240.0f, 1.0f, 90.0f, BbdExciterGroup, 1.0f},
    {"ex_mask", "Masque", 0.0f, 255.0f, 1.0f, 255.0f, BbdExciterGroup, 1.0f},
    {"ex_fixed", "Fixe", 0.0f, 1.0f, 1.0f, 1.0f, BbdExciterGroup, 1.0f},
    {"ex_freq", "Sinus Hz", 0.5f, 880.0f, 0.001f, 55.0f, BbdExciterGroup, 0.3f},
    {"ex_loop", "Boucle", 0.0f, 1.0f, 1.0f, 1.0f, BbdExciterGroup, 1.0f},
    {"ex_link", "Lier sinus", 0.f, 1.f, 1.f, 1.f, BbdExciterGroup, 1.f},
    {"be_n", "Etages", 0.0f, 5.0f, 1.0f, 3.0f, BbdEngineGroup, 1.0f},
    {"be_hz", "Freq. Hz", 0.5f, 880.0f, 0.00001f, 110.0f, BbdEngineGroup, 0.25f},
    {"be_fb", "Retour", -0.9999f, 0.9999f, 0.00001f, 0.975f, BbdEngineGroup, 1.0f},
    {"be_cut", "Filtre Hz", 400.0f, 16000.0f, 50.0f, 6900.0f, BbdEngineGroup, 1.0f},
    {"be_rate", "LFO Hz", 0.1f, 200.0f, 0.01f, 1.0f, BbdEngineGroup, 1.0f},
    {"be_depth", "LFO %", 0.0f, 60.0f, 0.1f, 0.0f, BbdEngineGroup, 1.0f},
    {"be_tail", "Duree s", 0.0f, 60.0f, 0.1f, 0.0f, BbdEngineGroup, 1.0f},
    {"be_lock", "Horloge fixe", 0.f, 1.f, 1.f, 0.f, BbdEngineGroup, 1.f},
    {"bo_vol", "Volume", 0.0f, 100.0f, 1.0f, 36.0f, BbdOutGroup, 1.0f},
    {"bo_shape", "Sculpter", 0.0f, 1.0f, 1.0f, 0.0f, BbdOutGroup, 1.0f},
    {"bo_hp", "Coupe-bas", 10.0f, 350.0f, 1.0f, 35.0f, BbdOutGroup, 1.0f},
    {"bo_lp", "Coupe-haut", 300.0f, 18000.0f, 50.0f, 4500.0f, BbdOutGroup, 1.0f},
    {"bo_space", "Espace %", 0.0f, 100.0f, 1.0f, 45.0f, BbdOutGroup, 1.0f},
}};
struct LifeParameters {
    std::array<double, lifeFieldCount> v{};
    LifeParameters() {
        for (std::size_t i = 0; i < v.size(); ++i)
            v[i] = lifeFields[i].initial;
    }
    double operator[](int i) const { return v[std::size_t(i)]; }
    double& operator[](int i) { return v[std::size_t(i)]; }
};
inline bool isLife(int t) {
    return t == lifeDriftGroup || t == lifeTapeGroup || t == lifeKickGroup || t == lifeControl1Group ||
           t == lifeControl2Group || t == bbdGroup || t == filterLabGroup ||
           (t >= BbdExciterGroup && t <= BbdOutGroup);
}
} // namespace anks
