#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

#define Α "puzzle.txt"

std::vector<std::string> Β()
{
    std::vector<std::string> γ;
    std::ifstream δ(Α);

    if (!δ.is_open())
        return γ;

    std::string ε;

    while (std::getline(δ, ε))
        γ.push_back(ε);

    return γ;
}

int Ζ(const std::string& η)
{
    const int θ = static_cast<int>(η.size());

    std::unordered_set<char> ι;

    for (char κ : η)
        if (κ != '?')
            ι.insert(κ);

    for (int λ = 1; λ <= θ; ++λ)
    {
        std::string μ(λ, '?');
        bool ν = true;

        for (int ξ = 0; ξ < θ && ν; ++ξ)
        {
            if (η[ξ] == '?')
                continue;

            int ο = ξ % λ;

            if (μ[ο] == '?')
                μ[ο] = η[ξ];
            else if (μ[ο] != η[ξ])
                ν = false;
        }

        if (!ν)
            continue;

        char π = ι.empty() ? 'a' : *ι.begin();

        for (char& ρ : μ)
            if (ρ == '?')
                ρ = π;

        for (int σ = 0; σ < θ && ν; ++σ)
            if (η[σ] != '?' && η[σ] != μ[σ % λ])
                ν = false;

        if (ν)
            return λ;
    }

    return θ;
}

std::string Τ(const std::vector<std::string>& υ)
{
    std::string φ;

    for (const auto& χ : υ)
        φ += χ;

    return φ;
}

int main()
{
    std::vector<std::string> ψ = Β();

    int ω = 0;

    for (const std::string& αα : ψ)
        ω += Ζ(αα);

    std::cout << "Part 1: " << ω << std::endl;

    std::string αβ = Τ(ψ);

    int αγ = Ζ(αβ);

    std::cout << "Part 2: " << αγ << std::endl;

    return 0;
}
