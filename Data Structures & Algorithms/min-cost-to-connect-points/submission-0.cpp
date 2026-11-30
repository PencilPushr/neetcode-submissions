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

    Kruskals
*/
    int minCostConnectPoints(vector<vector<int>>& points) 
    {
        const int n = points.size();

        vector< bool > visited( n, false );
        vector< int > minDist( n, INT_MAX );

        minDist[ 0 ] = 0;

        int result = 0;

        // walkthrough:
        /*
            visited = [ true, false, false, false, false ];
            minDist = [    0,     4,     6,     6,     6 ];
            result  = 0;
        */

        // Alt: Use a remaining pool instead
        /*
            vector< int > remaining( n );
            std::iota( remaining.begin(), remaining.end(), 0 );   // 0..n-1

            while( !remaining.empty() )
{
        */

        // For every point
        for( int i = 0; i < n; ++i )
        {
            int u = -1;

            // Get first u that isn't visited with smallest distance
            for( int j = 0; j < n; ++j )
                if ( !visited[ j ] && ( u == -1 || minDist[ j ] < minDist[ u ] ) )
                    u = j; // We pick j = 2 (mindist = 4)

            // Update memory
            visited[ u ] = true;
            result += minDist[ u ];

            // update min distance from u to v
            for( int v = 0; v < n; ++v )
            {
                if ( visited[ v ] ) 
                    continue;

                int curDist = std::abs( points[ u ][ 0 ] - points[ v ][ 0 ] )
                            + std::abs( points[ u ][ 1 ] - points[ v ][ 1 ] );

                // v = 0, 0 is smaller, skip
                // v = 1, - skipped with guard clause
                minDist[ v ] = std::min( minDist[ v ], curDist );
            }
        }

        return result;
    }
};
