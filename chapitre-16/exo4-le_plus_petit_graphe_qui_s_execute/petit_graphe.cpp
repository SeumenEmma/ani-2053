#include "NKGraph/NkGraphDocument.h"
#include "NKGraph/NkNodeGraph.h"

#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::graph;

static float CalculerSeul(float a, float b)
{
    return a + b;
}

static float EvaluerGraphe(
    const NkEvalPlan& plan,
    NkNodeId addition,
    NkNodeId affichage,
    int socketTexte,
    float valeurAddition)
{
    for (uint32 i = 0; i < plan.Size(); ++i)
    {
        const NkEvalStep& step = plan.steps[i];

        if (step.node != affichage)
            continue;

        for (uint32 j = 0; j < step.inputs.Size(); ++j)
        {
            const NkEvalInput& input = step.inputs[j];

            if (input.dstSocket != socketTexte)
                continue;

            if (input.srcStep == NK_EVAL_NO_SOURCE)
                return 0.0f;

            if (input.srcStep >= plan.Size())
                return 0.0f;

            if (plan.steps[input.srcStep].node == addition)
                return valeurAddition;
        }
    }

    return 0.0f;
}

int main()
{
    NkGraphDocument document;
    const uint32 graphId = document.AddGraph("petit_graphe");
    document.SetRoot(graphId);

    NkNodeGraph& graph = document.GraphAt(graphId);

    const NkTypeId reel = graph.RegisterType("reel");
    const NkTypeId texte = graph.RegisterType("texte");

    const NkNodeId evenement = graph.AddNode("evenement", "Evenement");
    const NkNodeId addition = graph.AddNode("addition", "Addition");
    const NkNodeId affichage = graph.AddNode("affichage", "Affichage");

    graph.AddSocket(evenement, "apres", reel,
                    NkSocketDir::Output, NkSocketFamily::Exec);

    graph.AddSocket(affichage, "avant", reel,
                    NkSocketDir::Input, NkSocketFamily::Exec);

    graph.AddSocket(addition, "A", reel, NkSocketDir::Input);
    graph.AddSocket(addition, "B", reel, NkSocketDir::Input);
    graph.AddSocket(addition, "resultat", reel, NkSocketDir::Output);

    graph.AddSocket(affichage, "texte", texte, NkSocketDir::Input);

    graph.SetSocketDefault(addition, "A", NkSocketDir::Input,
                           NkValueReal(reel, 2.0f));

    graph.SetSocketDefault(addition, "B", NkSocketDir::Input,
                           NkValueReal(reel, 3.0f));

    const int socketTexte =
        graph.Find(affichage)->FindSocket("texte", NkSocketDir::Input);

    const NkLinkError lienExec =
        graph.Connect(evenement, "apres", affichage, "avant");

    const NkLinkError lienDonnees =
        graph.Connect(addition, "resultat", affichage, "texte");

    NkEvalPlan plan;
    const NkPlanError erreurPlan = document.BuildPlan(plan);

    const float a =
        graph.SocketDefault(addition, "A", NkSocketDir::Input)->numbers[0];

    const float b =
        graph.SocketDefault(addition, "B", NkSocketDir::Input)->numbers[0];

    const float seul = CalculerSeul(a, b);

    const float dansGraphe =
        EvaluerGraphe(plan, addition, affichage, socketTexte, seul);

    std::printf("through the graph : %.1f\n", dansGraphe);
    std::printf("the node alone : %.1f\n", seul);

    std::printf("Connect exec : %s\n", NkLinkErrorName(lienExec));
    std::printf("Connect data : %s\n", NkLinkErrorName(lienDonnees));
    std::printf("BuildPlan : %s\n", NkPlanErrorName(erreurPlan));
    std::printf("plan steps : %u\n", static_cast<unsigned>(plan.Size()));

    if (dansGraphe != seul)
    {
        // Correction : autoriser la liaison reel -> texte.
        graph.AllowConversion(reel, texte);

        const NkLinkError lienCorrige =
            graph.Connect(addition, "resultat", affichage, "texte");

        NkEvalPlan planCorrige;
        const NkPlanError erreurCorrige =
            document.BuildPlan(planCorrige);

        const float apresCorrection =
            EvaluerGraphe(planCorrige, addition, affichage,
                          socketTexte, seul);

        std::printf("Connect after fix : %s\n",
                    NkLinkErrorName(lienCorrige));
        std::printf("BuildPlan after fix : %s\n",
                    NkPlanErrorName(erreurCorrige));
        std::printf("after the fix : %.1f\n", apresCorrection);
    }
    else
    {
        std::printf("after the fix : %.1f\n", dansGraphe);
    }

    return 0;
}