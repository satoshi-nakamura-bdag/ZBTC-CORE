import SwiftUI

@main
struct ZBTCWalletApp: App {
    var body: some Scene {
        WindowGroup {
            WalletHomeView()
                .preferredColorScheme(.dark)
        }
    }
}
