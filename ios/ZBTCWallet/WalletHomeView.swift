import SwiftUI

private enum WalletPalette {
    static let background = Color(red: 8 / 255, green: 9 / 255, blue: 11 / 255)
    static let panel = Color(red: 21 / 255, green: 23 / 255, blue: 27 / 255)
    static let silver = Color(red: 226 / 255, green: 229 / 255, blue: 233 / 255)
    static let muted = Color(red: 146 / 255, green: 153 / 255, blue: 163 / 255)
}

struct WalletHomeView: View {
    var body: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 24) {
                header
                balanceCard
                actions
                activity
                securityNote
            }
            .padding(.horizontal, 20)
            .padding(.top, 18)
            .padding(.bottom, 28)
        }
        .background(WalletPalette.background.ignoresSafeArea())
    }

    private var header: some View {
        HStack {
            VStack(alignment: .leading, spacing: 4) {
                Text("ZBTC")
                    .font(.system(size: 24, weight: .bold, design: .rounded))
                    .tracking(3)
                    .foregroundStyle(WalletPalette.silver)
                Text("YOUR MONEY. YOUR KEYS.")
                    .font(.system(size: 9, weight: .medium))
                    .tracking(1.8)
                    .foregroundStyle(WalletPalette.muted)
            }
            Spacer()
            Text("Z")
                .font(.system(size: 19, weight: .bold, design: .rounded))
                .foregroundStyle(WalletPalette.silver)
                .frame(width: 42, height: 42)
                .background(WalletPalette.panel, in: Circle())
        }
    }

    private var balanceCard: some View {
        VStack(alignment: .leading, spacing: 14) {
            Text("TOTAL BALANCE")
                .font(.system(size: 10, weight: .semibold))
                .tracking(2)
                .foregroundStyle(WalletPalette.muted)
            Text("— ZBTC")
                .font(.system(size: 35, weight: .semibold, design: .rounded))
                .foregroundStyle(WalletPalette.silver)
            Text("Create or restore a wallet to view your balance.")
                .font(.system(size: 12))
                .foregroundStyle(WalletPalette.muted)
            Text("MAINNET NOT LIVE")
                .font(.system(size: 9, weight: .semibold))
                .tracking(1)
                .foregroundStyle(WalletPalette.silver)
                .padding(.horizontal, 11)
                .padding(.vertical, 8)
                .background(Color.white.opacity(0.10), in: Capsule())
        }
        .frame(maxWidth: .infinity, alignment: .leading)
        .padding(22)
        .background(
            LinearGradient(
                colors: [Color(white: 0.17), WalletPalette.panel, Color(white: 0.06)],
                startPoint: .topLeading,
                endPoint: .bottomTrailing
            ),
            in: RoundedRectangle(cornerRadius: 26)
        )
        .overlay(RoundedRectangle(cornerRadius: 26).stroke(Color.white.opacity(0.07)))
    }

    private var actions: some View {
        HStack(spacing: 10) {
            actionButton("Receive", prominent: true)
            actionButton("Send", prominent: false)
            actionButton("Buy", prominent: false)
        }
    }

    private func actionButton(_ title: String, prominent: Bool) -> some View {
        Button(action: {}) {
            Text(title)
                .font(.system(size: 14, weight: .semibold))
                .frame(maxWidth: .infinity)
                .frame(height: 50)
                .foregroundStyle(prominent ? WalletPalette.background : WalletPalette.silver)
                .background(prominent ? WalletPalette.silver : WalletPalette.panel, in: RoundedRectangle(cornerRadius: 15))
                .overlay(RoundedRectangle(cornerRadius: 15).stroke(Color.white.opacity(prominent ? 0 : 0.12)))
        }
        .buttonStyle(.plain)
        .disabled(true)
    }

    private var activity: some View {
        VStack(alignment: .leading, spacing: 12) {
            HStack {
                Text("Recent activity")
                    .font(.system(size: 17, weight: .semibold))
                    .foregroundStyle(WalletPalette.silver)
                Spacer()
                Text("VIEW ALL")
                    .font(.system(size: 9, weight: .semibold))
                    .tracking(1.2)
                    .foregroundStyle(WalletPalette.muted)
            }
            VStack(spacing: 7) {
                Text("No transactions yet")
                    .font(.system(size: 14, weight: .medium))
                    .foregroundStyle(WalletPalette.silver)
                Text("Your ZBTC activity will appear here.")
                    .font(.system(size: 12))
                    .foregroundStyle(WalletPalette.muted)
            }
            .frame(maxWidth: .infinity)
            .padding(22)
            .background(WalletPalette.panel, in: RoundedRectangle(cornerRadius: 20))
        }
    }

    private var securityNote: some View {
        VStack(spacing: 6) {
            Text("SELF-CUSTODY WALLET")
                .font(.system(size: 9, weight: .semibold))
                .tracking(1.6)
                .foregroundStyle(WalletPalette.silver)
            Text("Keys stay under your control. Never share your recovery phrase.")
                .font(.system(size: 10))
                .foregroundStyle(WalletPalette.muted)
                .multilineTextAlignment(.center)
        }
        .frame(maxWidth: .infinity)
    }
}
