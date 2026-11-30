class Solution {
public:
/*
    I can only think of an O(V^2 - V) solultion.

    For every point, we don't create an adj list, instead we loop through
    And check for the smallest euclidin distance.

    This is a graph problem, but Im not sure how else to approach the problem.
    Then we just need to connect everything up with DSU?
    As we have already searched for the closest option, we can eliminate it from the rest of the 
    "remaining pool"

    an alternative maybe slightly more efficient approach is to apply sorting, so points
    are closer together based on their distance? 
    -------------------------

    Prims:
    Create a remaining pool, for every node (u) iterate through every other node (not just neighbours) and find
    GLOBALLY the cheapest link, by connecting all other nodes to u.
    Update remaining/pop, and set u to visited and then select the next unvisited node, that had the cheapest conn.
    Connect it in the update memory ( result += distance[ u ] );

    Kruskals:

*/

struct Edge
{
    int u;
    int v;
    int weight;
};

vector< int > parents;
vector< int > sz;

    int find( int u )
    {
        if ( parents[ u ] == u )
            return u;

        return parents[ u ] = find( parents[ u ] );
    }

    bool unite( int u, int v )
    {
        int rootU = find( u );
        int rootV = find( v );

        // These are already connected components.
        if ( rootU == rootV )
            return false; 

        // We want to select the larger heap of elements
        if ( sz[ rootU ] < sz[ rootV ] )
            std::swap( rootU, rootV );

        parents[ rootV ] = rootU;
        sz[ rootU ] += sz[ rootV ];

        return true;
    }

    int minCostConnectPoints(vector<vector<int>>& points) 
    {
        const int n = points.size();

        // Init dsu
        sz.assign( n, 1 );
        parents.resize( n );
        std::iota( parents.begin(), parents.end(), 0 );

        // Connect all components.
        vector< Edge > edges;

        for( int i = 0; i < n; ++i )
            for( int j = i + 1; j < n; ++j )
            {
                auto& u = points[ i ];
                auto& v = points[ j ];

                int dist =  abs( u[ 0 ] - v[ 0 ] ) +
                            abs( u[ 1 ] - v[ 1 ] );
                edges.push_back( { i, j, dist } );
            }

        // Sort them based on distance
        std::sort( edges.begin(), edges.end(), []( const Edge& a, const Edge& b )
                                                 { return a.weight < b.weight; } 
        );

        // Now we have the smallest weights/connection between each node.
        // Just add them to the DSU and return?

        int result = 0;
        int components = 0;
        
        for( int i = 0; i < edges.size(); ++i )
        {
            // Added new edge to MST
            if ( unite( edges[ i ].u , edges[ i ].v ))
            {
                if ( components == n - 1 )
                    break;
                
                result += edges[ i ].weight;

                ++components;
            }
        }

        return result;
    }
};
